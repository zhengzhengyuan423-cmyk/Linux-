#include "BlockQueue.hpp"
#include <unistd.h>
#include <vector>
#include <ctime>

void Produce(BlockQueue<Task> &bq)
{
    char s[4] = {'+', '-', '*', '/'};
    while (true)
    {
        int x = rand() % 10;
        int y = rand() % 10;
        char op = s[rand() % 4];
        Task t(x, y, op);
        std::cout << "[生产者" << pthread_self() << "] 放入任务: " << t.DebugString() << std::endl;
        bq.Execute(t);

        usleep(500000);
    }
}
void Consume(BlockQueue<Task> &bq)
{
    while (true)
    {
        sleep(1);
        Task t = bq.Pop();
        std::cout << "[消费者" << pthread_self() << "] 提取任务并处理... " << std::endl;
        t();
    }
}
int main()
{
    srand(time(NULL));
    BlockQueue<Task> bq(10); // 容量为10

    std::vector<pthread *> producers;
    std::vector<pthread *> consumers;

    // 1. 创建 3 个生产者
    for (int i = 0; i < 3; i++)
    {
        std::string name = "producer-" + std::to_string(i);
        // 这里使用 lambda 表达式捕获 bq 的引用
        std::cout << name << std::endl;
        producers.push_back(new pthread([&bq]()
                                        { Produce(bq); }, name));
    }

    // 2. 创建 2 个消费者
    for (int i = 0; i < 2; i++)
    {
        std::string name = "consumer-" + std::to_string(i);
        std::cout << name << std::endl;
        consumers.push_back(new pthread([&bq]()
                                        { Consume(bq); }, name));
    }

    // 3. 统一启动
    for (auto p : producers)
        p->Start();
    for (auto c : consumers)
        c->Start();

    // 4. 等待回收
    for (auto p : producers)
        p->Join();
    for (auto c : consumers)
        c->Join();

    return 0;
}