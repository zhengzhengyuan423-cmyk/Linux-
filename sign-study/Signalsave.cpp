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

    std::cout << "  Block:";
    printSigSet(&b);
    std::cout << "  Pending:";
    printSigSet(&p);
    std::cout << std::endl;
}

// 自定义信号处理函数
void handler(int signo)
{
    std::cout << "\n>>> 捕捉到信号: " << signo << std::endl;
    // 在 Handler 执行期间，观察 Block 位图的变化
    for (int i = 0; i < 3; i++)
    {
        std::cout << "信号" << signo;
        showTables();
        sleep(1);
    }
    std::cout << ">>> 信号 " << signo << " 处理完毕，退出 Handler" << std::endl;
}

int main()
{
    signal(SIGINT, handler);  // 2号信号
    signal(SIGQUIT, handler); // 3号信号

    sigset_t set;
    sigemptyset(&set);
    sigaddset(&set, SIGINT); // 初始时我们先手动屏蔽 SIGINT
    sigprocmask(SIG_BLOCK, &set, NULL);

    std::cout << "PID: " << getpid() << "\n";
    std::cout << "初始情况";
    showTables();
    int count = 0;
    while (true)
    {
        std::cout << "进入循环 ";
        showTables();
        sleep(1);
        count++;

        // 3. 10秒后解除屏蔽
        if (count == 5)
        {
            std::cout << ">>> 倒计时结束：解除 SIGINT 屏蔽！" << std::endl;
            sigemptyset(&set);
            sigprocmask(SIG_SETMASK, &set, NULL);
        }
    }

    return 0;
}