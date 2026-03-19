#include <cstdio>
#include <csignal>
// int quit = 0;
volatile int quit = 0;
void handler(int signo)
{
    printf("捕捉到信号\n");
    quit = 1; // 信号捕捉函数修改全局变量
}

int main()
{
    signal(SIGINT, handler);
    while (!quit)
    {
        // 执行一些任务
    }
    printf("进程安全退出\n");
    return 0;
}