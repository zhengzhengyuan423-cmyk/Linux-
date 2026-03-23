#include "ProcessPool.hpp"

int main()
{
    // 创建一个包含 5 个子进程的进程池
    ProcessPool *pool = new ProcessPool(5);

    // 1. 初始化并启动
    if (!pool->InitAndStart())
    {
        std::cerr << "进程池启动失败！" << std::endl;
        return 1;
    }

    // 2. 父进程开始分发任务（比如分发 10 个任务）
    pool->DispatchTasks(10);

    // 3. 任务处理完毕，优雅退出
    pool->Quit();

    delete pool;
    return 0;
}