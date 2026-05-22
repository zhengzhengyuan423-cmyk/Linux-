#include <iostream>
#include <ctime>
#include <vector>
#include <unistd.h>
#include "Threadpool.hpp"

using namespace std;

// 生产者逻辑
void ProducerRoutine(Threadpool<Task> *tp, int count, string name)
{
    char ops[] = "+-*/";
    for (int i = 0; i < count; ++i)
    {
        int x = rand() % 100;
        int y = rand() % 10 + 1; // 避免除0
        char op = ops[rand() % 4];

        Task t(x, y, op);
        if (!(tp->Enqueue(t)))
        {
            LOG(LogLevel::INFO) << name.c_str() << "任务被退回，准备退出";
            return;
        }

        // 使用 printf 保证多线程输出不被打断
        printf("[%s] 派发任务: %s\n", name.c_str(), t.DebugString().c_str());

        usleep(300000);
    }
    printf("[%s] 任务派发完毕，生产者退出。\n", name.c_str());
}

int main()
{
    srand((unsigned int)time(nullptr));

    // 1. 获取线程池单例 (5个消费者线程，队列容量10)
    auto tp = Threadpool<Task>::GetInstance(5, 10);

    // 2. 创建 3 个生产者线程
    vector<pthread *> producers;
    producers.push_back(new pthread([tp]()
                                    { ProducerRoutine(tp, 10, "Producer-1"); }, "P1"));
    producers.push_back(new pthread([tp]()
                                    { ProducerRoutine(tp, 50, "Producer-2"); }, "P2"));
    producers.push_back(new pthread([tp]()
                                    { ProducerRoutine(tp, 30, "Producer-3"); }, "P3"));

    // 3. 主线程模拟管理逻辑：观察并计时
    int monitor_time = 5;
    LOG(LogLevel::INFO) << monitor_time << " 秒后关停线程池...";

    // 4. 启动所有生产者
    for (auto p : producers)
        p->Start();

    while (monitor_time--)
    {
        sleep(1);
    }

    // 5. 关停线程池
    LOG(LogLevel::INFO) << "时间到";
    tp->Stop();

    // 6. 回收生产者线程资源
    for (auto p : producers)
    {
        p->Join();
        delete p;
    }

    LOG(LogLevel::INFO) << "所有生产者已回收，主程序正常退出。";

    return 0;
}