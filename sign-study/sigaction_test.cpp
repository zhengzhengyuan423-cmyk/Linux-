#include <iostream>
#include <signal.h>
#include <unistd.h>
#include <iomanip>

// 打印位图
void printSigSet(sigset_t *set)
{
    for (int i = 31; i >= 1; i--)
    {
        if (sigismember(set, i))
            std::cout << "1";
        else
            std::cout << "0";
    }
}

// 同时读取并打印 Block 和 Pending
void showTables()
{
    sigset_t b, p;
    sigprocmask(SIG_BLOCK, NULL, &b); // 获取当前 Block
    sigpending(&p);                   // 获取当前 Pending

    std::cout << "Block:";
    printSigSet(&b);
    std::cout << "  Pending:";
    printSigSet(&p);
    std::cout << std::endl;
}

void my_handler(int signo)
{
    std::cout << "捕捉到信号: " << signo << std::endl;

    // 此时你会发现，SIGINT (2) 和我们在 sa_mask 里设定的信号都会在 Block 位图中显示为 1
    for (int i = 0; i < 3; ++i)
    {
        showTables();
        sleep(2);
    }

    std::cout << "捕捉" << signo << "号信号完成" << std::endl;
}

int main()
{
    struct sigaction act;

    act.sa_handler = my_handler;
    act.sa_flags = 0; // 默认

    // 在处理 SIGINT 时，强制屏蔽 SIGQUIT (3号信号)
    sigemptyset(&act.sa_mask); // 先初始化
    sigaddset(&act.sa_mask, SIGQUIT);

    // 注册两个信号
    sigaction(SIGINT, &act, nullptr);
    sigaction(SIGQUIT, &act, nullptr);

    std::cout << "PID: " << getpid() << std::endl;

    while (true)
    {
        pause();
    }

    return 0;
}