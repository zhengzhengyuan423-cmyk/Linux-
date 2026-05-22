#include <iostream>
#include <pthread.h>
#include <unistd.h>
#include <vector>
#include <cstring>

using namespace std;

// 线程参数结构体
struct ThreadData
{
    int id;
    std::string name;
};

void *thread_routine(void *arg)
{
    ThreadData *td = static_cast<ThreadData *>(arg);
    // 这是想把自己想要参数传进来的常用方法

    // 内部改名，线程名最长16个字节
    pthread_setname_np(pthread_self(), td->name.c_str());

    // 分离Thread_1
    if (td->id == 1)
    {
        pthread_detach(pthread_self());
        std::cout << "[Notice] " << td->name << " has detached itself." << std::endl;
    }

    for (int i = 0; i < 5; ++i)
    {
        char actual_name[16];
        // 获取当前线程的名称 (内核维护在 task_struct 中)
        pthread_getname_np(pthread_self(), actual_name, sizeof(actual_name));

        std::cout << actual_name
                  << " | Logic ID: " << td->id
                  << " | Loop: " << i << std::endl;

        sleep(1); // sleep 是一个经典的取消点 (Cancellation Point)
    }

    std::cout << td->name << "退出" << std::endl;
    delete td;
    return nullptr;
}

int main()
{
    const int NUM_THREADS = 5;
    std::vector<pthread_t> tids(5); // 多线程用vector来维护

    // --- 线程创建与参数隔离 ---
    for (int i = 0; i < NUM_THREADS; ++i)
    {
        // 在堆上为每个线程申请独立空间，避免主线程栈上的 i 发生竞态
        ThreadData *td = new ThreadData;
        td->id = i;
        td->name = "Worker_" + std::to_string(i);

        pthread_create(&tids[i], nullptr, thread_routine, td);
    }

    sleep(1);
    std::cout << "取消 tids[0]" << std::endl;
    pthread_cancel(tids[0]);

    // 演示 pthread_join
    for (int i = 0; i < NUM_THREADS; ++i)
    {
        // 已经 detach 的线程不能 join，否则会报错
        if (i == 1)
        {
            std::cout << "Thread_1 is detached." << std::endl;
            continue;
        }

        void *retval;
        int res = pthread_join(tids[i], &retval);

        if (res == 0)
        {
            if (retval == PTHREAD_CANCELED)
                std::cout << "Thread_" << i << " was terminated by cancel." << std::endl;
            else
                std::cout << "Thread_" << i << " reaped successfully." << std::endl;
        }
    }
    return 0;
}
