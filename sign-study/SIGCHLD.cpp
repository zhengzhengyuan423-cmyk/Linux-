#include <iostream>
#include <signal.h>
#include <unistd.h>
#include <sys/wait.h>

/* // 1. 定义监控函数
void handler(int signo)
{
    std::cout << " 父进程捕捉到了信号: " << signo << std::endl;
    // 清理尸体
    while (waitpid(-1, nullptr, WNOHANG) > 0)
    {
        std::cout << " 已通过 waitpid 回收子进程资源。" << std::endl;
    }
}

int main()
{
    signal(17, handler);
    // 创建子进程
    int count = 0;
    while (count < 10)
    {
        pid_t pid = fork();
        if (pid == 0 && count != 5)
        {
            sleep(2);
            _exit(0);
        }
        std::cout << "父进程正在忙碌中... " << count++ << std::endl;
        sleep(1);
    }

    return 0;
} */

int main()
{
    signal(SIGCHLD, SIG_DFL);

    int count = 0;
    while (count < 10)
    {
        pid_t pid = fork();
        if (pid == 0 && count != 5)
        {
            sleep(5);
            _exit(0);
        }
        std::cout << "父进程正在忙碌中... " << count++ << std::endl;
        sleep(1);
    }
}
