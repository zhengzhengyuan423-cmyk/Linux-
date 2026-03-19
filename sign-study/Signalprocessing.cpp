#include <iostream>
#include <csignal>  // signal 头文件
#include <unistd.h> // getpid, sleep 头文件

// 1. 自定义处理函数 (Catching)
void myhandler(int sig)
{
    std::cout << "\n[自定义捕获] 接收到信号 " << sig << " (SIGINT)，但我选择不退出！" << std::endl;
}

int main()
{
    std::cout << "当前进程 PID: " << getpid() << std::endl;

    // --- A. 自定义捕获 (SIGINT: Ctrl+C) ---
    // 当按下 Ctrl+C 时，不再终止进程，而是执行 my_handler
    signal(SIGINT, myhandler);

    // --- B. 忽略信号 (SIGQUIT: Ctrl+\) ---
    // 当按下 Ctrl+\ 时，系统原本会终止进程，现在会完全没反应
    signal(SIGQUIT, SIG_IGN);

    // --- C. 恢复默认动作 (SIGTERM: 默认终止) ---
    // 假设我们之前修改过 SIGTERM，现在将其改回系统默认动作
    signal(SIGTERM, SIG_DFL);

    while (true)
    {
        sleep(1);
    }

    return 0;
}