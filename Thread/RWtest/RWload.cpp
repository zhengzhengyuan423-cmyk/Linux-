#include <iostream>
#include <pthread.h>
#include <unistd.h>
#include "../Packaging_tool/tool.h"

pthread_rwlock_t rwlock = PTHREAD_RWLOCK_INITIALIZER;
int g_data = 0;

void *Reader(void *arg)
{
    int id = *(int *)arg;
    while (1)
    {
        pthread_rwlock_rdlock(&rwlock);
        // 读锁区间：多个读者可同时进入
        LOG(LogLevel::INFO) << "[读者 " << id << "] 读到数据: " << g_data;
        sleep(1); // 模拟读耗时，此时其他读者仍可并发读
        pthread_rwlock_unlock(&rwlock);
        sleep(1);
    }
    return nullptr;
}

void *Writer(void *arg)
{
    while (1)
    {
        sleep(1); // 模拟写的间隔
        pthread_rwlock_wrlock(&rwlock);
        // 写锁区间：独占，读者写者均被阻塞
        g_data += 10;
        LOG(LogLevel::INFO) << "[写者] 写入数据: " << g_data;
        pthread_rwlock_unlock(&rwlock);
    }
    return nullptr;
}

int main()
{
    pthread_t readers[3], writer;
    int ids[3] = {1, 2, 3};

    for (int i = 0; i < 3; i++)
        pthread_create(&readers[i], nullptr, Reader, &ids[i]);
    pthread_create(&writer, nullptr, Writer, nullptr);

    for (int i = 0; i < 3; i++)
        pthread_join(readers[i], nullptr);
    pthread_join(writer, nullptr);

    pthread_rwlock_destroy(&rwlock);
    return 0;
}