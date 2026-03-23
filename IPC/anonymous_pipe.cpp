#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>
#include <signal.h>

void readwait()
{
    int pipefd[2];
    pipe(pipefd);
    if (fork() == 0)
    {
        const char buf[12] = "hello Linux";
        close(pipefd[0]);
        // 子进程故意睡 3 秒，不写任何数据，也不关闭写端
        std::cout << "Child: 没写数据..." << std::endl;
        sleep(3);
        write(pipefd[1], buf, sizeof(buf));
        std::cout << "Child: 写完了，再睡3秒..." << std::endl;
        sleep(3);
        std::cout << "准备关闭写端" << std::endl;
        close(pipefd[1]);
        exit(0);
    }
    close(pipefd[1]);
    char buf[64];
    std::cout << "Parent: 尝试读取" << std::endl;
    // 此时会阻塞在这里，直到子进程写数据或关闭 FD
    ssize_t s = read(pipefd[0], buf, sizeof(buf));
    std::cout << "Parent: Read returned " << s << " bytes." << std::endl;
}

void writewait()
{
    int pipefd[2];
    pipe(pipefd);
    if (fork() == 0)
    {
        close(pipefd[1]);
        // 子进程不读，直接睡死
        sleep(5);
        while (true)
        {
            char buf[24];
            int s = read(pipefd[0], buf, 1);
            sleep(1);
            std::cout << s << " bytes." << std::endl;
        }
    }
    close(pipefd[0]);
    int count = 0;
    while (true)
    {
        char c = 'a';
        write(pipefd[1], &c, 1);
        // 打印写入的字节数，观察到一定数值后会停下
        std::cout << "Total bytes written: " << ++count << std::endl;
    }
}

void readEOF()
{
    int pipefd[2];
    pipe(pipefd);
    if (fork() == 0)
    {
        close(pipefd[0]);
        write(pipefd[1], "hello", 5);
        close(pipefd[1]); // 写完立刻关闭写端
        std::cout << "Child: Write-end closed." << std::endl;
        exit(0);
    }
    close(pipefd[1]);
    sleep(2); // 确保子进程已经关闭写端
    char buf[64];
    while (true)
    {
        ssize_t s = read(pipefd[0], buf, sizeof(buf) - 1);
        if (s > 0)
        {
            buf[s] = 0;
            std::cout << "Parent get data: " << buf << std::endl;
        }
        else if (s == 0)
        {
            // 关键：read 返回 0 代表 EOF
            std::cout << "Parent: EOF !" << std::endl;
            break;
        }
    }
}

void sispipe()
{
    int pipefd[2];
    pipe(pipefd);
    pid_t id = fork();
    if (id == 0)
    {
        close(pipefd[1]);
        close(pipefd[0]); // 子进程迅速关闭读端并退出
        std::cout << "Child: Read-end closed, exiting..." << std::endl;
        exit(0);
    }
    close(pipefd[0]);
    sleep(2); // 确保读端已彻底关闭

    std::cout << "Parent: 尝试写入" << std::endl;
    // 此时内核会向父进程发送 SIGPIPE 信号
    ssize_t s = write(pipefd[1], "test", 4);

    // 如果没有处理 SIGPIPE，这一行永远不会打印
    std::cout << "Parent: Write returned " << s << std::endl;

    int status = 0;
    waitpid(id, &status, 0);
}

int main()
{
    readwait();
    return 0;
}