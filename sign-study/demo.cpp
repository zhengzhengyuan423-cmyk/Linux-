#include <iostream>
#include <csignal>  // signal 头文件
#include <unistd.h> // getpid, sleep 头文件
#include <sys/types.h>
#include <sys/wait.h>
/* void myhandler(int sig)
{
    std::cout << "\n接收到信号 " << sig << "：(SIGINT)" << std::endl;
}

int main()
{
    std::cout << "当前进程 PID: " << getpid() << std::endl;
    signal(SIGINT, myhandler);
    while (true)
        sleep(1);

    return 0;
} */

/*  int main()
 {
     while (true)
     {
         std::cout << "进程 [" << getpid() << "] 正在运行..." << std::endl;
         sleep(3);
     }
     return 0;
 } */

/* void handler(int sig)
{
    std::cout << "捕获到信号: " << sig << std::endl;
    fflush(stdout);
}

int main(int argc, char *argv[])
{
    std::string mode = argv[1];
    signal(SIGINT, handler);  // 为 kill/raise 测试准备
    signal(SIGABRT, handler); // 为 abort 测试准备

    if (mode == "kill")
    {
        pid_t id = fork();
        if (id == 0)
        {
            std::cout << "子进程运行中..." << std::endl;
            while (true)
                sleep(1);
        }
        else
        {
            sleep(2);
            std::cout << "父进程通过 kill 发送 SIGINT 给子进程 " << id << std::endl;
            kill(id, SIGINT);
            sleep(1);
            kill(id, SIGKILL); // 彻底杀掉子进程
            wait(nullptr);
        }
    }

    else if (mode == "raise")
    {
        std::cout << "通过 raise 触发 SIGINT..." << std::endl;
        sleep(1);
        raise(SIGINT);
        std::cout << "raise 后的代码继续执行" << std::endl;
    }

    else if (mode == "abort")
    {
        std::cout << "准备调用 abort..." << std::endl;
        sleep(1);
        abort();
        std::cout << "这一行永远不会被打印" << std::endl;
    }

    return 0;
}
 */
/* struct timer_list
{
    struct list_head entry;
    unsigned long expires;
    void (*function)(unsigned long);
    unsigned long data;
    struct tvec_t_base_s *base;
}; */

void handler(int sig)
{
    printf("catch a sig : %d\n", sig);
    exit(1);
}

/* int main()
{
       for (int i = 0; i <= 31; i++)
       {
           signal(i, handler);
       }
    sleep(1);
    int a = 10;
    a /= 0;
    while (1)
        ;
    return 0;
} */
int main()
{
    /*     for (int i = 0; i <= 31; i++)
        {
            signal(i, handler);
        } */
    sleep(1);
    int *p = NULL;
    *p = 100;
    while (1)
        ;
    return 0;
}