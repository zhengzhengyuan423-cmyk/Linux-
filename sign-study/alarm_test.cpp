#include <iostream>
#include <unistd.h>
#include <csignal>

void handler(int sig)
{
    std::cout << "闹钟响了！收到信号: " << sig << std::endl;
}

void test1()
{
    signal(SIGALRM, handler);

    std::cout << "设定 5 秒闹钟" << std::endl;
    alarm(5);
    sleep(2);
    std::cout << "改设 4 秒闹钟。" << std::endl;
    unsigned int remaining = alarm(4);
    std::cout << "旧闹钟剩下的时间是: " << remaining << " 秒" << std::endl;

    // 此时程序会等待 4 秒后触发 handler
    while (true)
        pause(); // 让进程挂起等待信号
}

void testhaveIO()
{
    int count = 0;
    alarm(1);
    while (true)
    {
        std::cout << "count : " << count << std::endl;
        count++;
    }
}

int count = 0;
void handler1(int signumber)
{
    std::cout << "count : " << count << std::endl;
    exit(0);
}

void testnoIO()
{
    signal(SIGALRM, handler1);
    alarm(1);
    while (true)
    {
        count++;
    }
}

int main()
{
    testnoIO();
}