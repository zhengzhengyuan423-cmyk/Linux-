#include <iostream>
#include <pthread.h>
#include <vector>
#include <string>
#include <unistd.h>

int tickets = 0; // 初始没票
pthread_mutex_t mtx = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

void *consumer(void *arg)
{
    std::string name = static_cast<const char *>(arg);
    while (true)
    {
        pthread_mutex_lock(&mtx);

        while (tickets == 0)
        {
            pthread_cond_wait(&cond, &mtx);
        }

        std::cout << name << " 抢到了票，剩余: " << --tickets << std::endl;

        pthread_mutex_unlock(&mtx);
        usleep(1000);
    }
    return nullptr;
}

void *producer(void *arg)
{
    while (true)
    {
        sleep(2); // 每2秒补一次票
        pthread_mutex_lock(&mtx);
        tickets += 10;
        std::cout << "[系统提示] 已补票 10 张\n"
                  << std::endl;

        // 唤醒在该条件变量下等待的一个线程
        pthread_cond_signal(&cond);

        pthread_mutex_unlock(&mtx);
    }
    return nullptr;
}

int main()
{
    pthread_t t1, t2, p;
    pthread_create(&t1, nullptr, consumer, (void *)"Thread_A");
    pthread_create(&t2, nullptr, consumer, (void *)"Thread_B");
    pthread_create(&p, nullptr, producer, nullptr);

    pthread_join(t1, nullptr);
    pthread_join(t2, nullptr);
    pthread_join(p, nullptr);
    return 0;
}