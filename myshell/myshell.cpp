#include "myshell.hpp"

vector<string> g_args;
vector<string> g_env_list;
int redir = 0;
string filename = "";
int lastcode = 0;

void InitEnv()
{
    g_env_list.clear();
    extern char **environ;
    for (int i = 0; environ[i]; i++)
    {
        g_env_list.push_back(environ[i]);
    }
    g_env_list.push_back("myval=666");

    for (auto &e : g_env_list)
    {
        putenv((char *)e.c_str());
    }
}

string GetUserName()
{
    char *user = getenv("USER");
    if (user)
        return user;
    else
        return "None";
}

// Ubuntu下HostName是本地变量
string GetHostName()
{
    char name[256];
    if (gethostname(name, sizeof(name)) == 0)
    {
        return name;
    }
    return "None";
}

string GetPwd()
{
    char npwd[256];
    if (getcwd(npwd, sizeof(npwd)) != nullptr)
    {
        return npwd;
    }
    return "None";
}

string DirName(const string &pwd)
{
    if (pwd == "/")
        return "/";
    auto pos = pwd.rfind('/');
    if (pos != string::npos)
        return pwd.substr(pos + 1);
    else
        return "error";
}

void RedirCheck(string &cmd)
{
    // 清空上一条命令
    redir = 0;
    filename.clear();
    // Lambda表达式
    auto check = [&](string symbol, int type) -> bool
    {
        auto pos = cmd.find(symbol);
        if (pos == string::npos)
            return false;
        string temp = cmd.substr(pos + symbol.size());
        cmd = cmd.substr(0, pos); // 截断指令(这也是为什么要先做重定向检查)

        // 清理文件名前后的空格
        int start = 0;
        int end = (int)temp.size() - 1;

        // 1. 从左往右跳过空格
        while (start <= end && isspace(temp[start]))
            start++;
        // 2. 从右往左跳过空格
        while (end >= start && isspace(temp[end]))
            end--;
        // 3. 如果还有剩下内容，就是文件名
        if (start <= end)
            filename = temp.substr(start, end - start + 1);

        redir = type;
        return true;
    };

    // 检查是不是重定向，是的话修改上面两个全局变量
    //  注意检测顺序：先检测 >> 再检测 >
    if (check(">>", APPEND_REDIR))
        return;
    if (check(">", OUTPUT_REDIR))
        return;
    if (check("<", INPUT_REDIR))
        return;
}

bool CommandParse(string &line)
{
    g_args.clear();
    stringstream ss(line);
    string words;
    while (ss >> words)
    {
        g_args.push_back(words);
        words.clear();
    }
    return !g_args.empty();
}
bool Cd()
{
    if (g_args.size() == 1)
        return true;
    string path;
    if (g_args[1] == "~")
    {
        path = getenv("HOME");
    }
    else if (g_args[1] == "-")
    {
        // 增加对 OLDPWD 的支持
        return true;
    }
    else
    {
        path = g_args[1];
    }

    if (chdir(path.c_str()) == 0)
    {
        setenv("PWD", GetPwd().c_str(), 1);
        lastcode = 0;
    }
    else
    {
        perror("cd");
        lastcode = 1;
    }
    return true;
}

void Echo()
{
    if (g_args.size() < 2)
    {
        std::cout << std::endl;
        return;
    }

    string content;

    // 1. 优先处理特殊符号 $?
    if (g_args[1] == "$?")
    {
        content = to_string(lastcode);
    }
    // 2. 处理环境变量 $PATH 等
    else if (g_args[1][0] == '$')
    {
        string temp = g_args[1].substr(1);
        char *env_val = getenv(temp.c_str());
        if (env_val)
            content = env_val;
        else
            content = "";
    }
    // 3. 普通字符串拼接
    else
    {
        for (size_t i = 1; i < g_args.size(); ++i)
        {
            content += g_args[i];
            if (i != g_args.size() - 1)
                content += " ";
        }
    }

    if (redir == NONE_REDIR)
    {
        std::cout << content << std::endl;
    }
    else
    {
        // 打开文件
        int flags = O_WRONLY | O_CREAT;
        if (redir == OUTPUT_REDIR)
            flags |= O_TRUNC; // > 覆盖
        else if (redir == APPEND_REDIR)
            flags |= O_APPEND; // >> 追加

        int fd = open(filename.c_str(), flags, 0666);
        if (fd < 0)
        {
            perror("open");
            return;
        }

        // 写入内容并加换行
        std::string out_str = content + "\n";
        write(fd, out_str.c_str(), out_str.size());

        close(fd); // 记得关掉文件
    }

    lastcode = 0;
}

bool CheckAndExecBuiltin()
{
    if (g_args.empty())
        return false;

    if (g_args[0] == "cd")
    {
        return Cd();
    }
    else if (g_args[0] == "echo")
    {
        Echo();
        return true;
    }
    else if (g_args[0] == "exit")
    {
        cout << "程序已退出" << endl;
        exit(0);
    }
    else
        return false;
}

void Execute()
{
    int id = fork();
    // 重定向处理
    if (redir != NONE_REDIR)
    {
        int fd = -1;
        if (redir == INPUT_REDIR)
            fd = open(filename.c_str(), O_RDONLY);
        else if (redir == OUTPUT_REDIR)
            fd = open(filename.c_str(), O_CREAT | O_WRONLY | O_TRUNC, 0666);
        else if (redir == APPEND_REDIR)
            fd = open(filename.c_str(), O_CREAT | O_WRONLY | O_APPEND, 0666);

        if (fd < 0)
            exit(1);
        dup2(fd, (redir == INPUT_REDIR ? 0 : 1));
        close(fd);
    }
    if (id == 0)
    {
        std::vector<char *> argv;
        for (auto &s : g_args)
        {
            argv.push_back((char *)s.c_str());
        }
        argv.push_back(nullptr);

        // 使用 .data() 获取数组首地址
        execvp(g_args[0].c_str(), argv.data());

        perror("execvp");
        exit(1);
    }

    int status;
    waitpid(id, &status, 0);
    if (WIFEXITED(status))
    {
        lastcode = WEXITSTATUS(status);
    }
}