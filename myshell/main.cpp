#include "myshell.hpp"

int main()
{
    // 初始化环境变量
    InitEnv();

    // 循环命令行
    while (true)
    {
        // 1.输出提示符
        printf(FORMAT, GetUserName().c_str(), GetHostName().c_str(), DirName(GetPwd()).c_str());
        fflush(stdout);

        // 2.获取用户输入命令
        string command;
        if (!getline(cin, command))
            break;
        if (command == "")
            continue;

        // 3.判断是否存在重定向（更新redir和filename）
        RedirCheck(command);

        // 4.解析命令，将一整个string字符串变为vector<string>
        if (!CommandParse(command))
            break;

        // 5.判断是否为内建命令
        if (CheckAndExecBuiltin())
            continue;

        // 6.判断是否为外部命令
        Execute();
    }
    return 0;
}