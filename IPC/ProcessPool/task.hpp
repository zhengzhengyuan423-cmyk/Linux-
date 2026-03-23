#pragma once
#include <iostream>
#include <vector>
#include <functional>
#include <ctime>
#include <unistd.h>
using namespace std;

using task_t = std::function<void()>;

// --- 模拟具体任务 ---
void PrintLog() { std::cout << "子进程 [" << getpid() << "] 正在日志记录..." << std::endl; }
void Download() { std::cout << "子进程 [" << getpid() << "] 正在执行下载..." << std::endl; }
void FlushNet() { std::cout << "子进程 [" << getpid() << "] 正在刷新网络..." << std::endl; }

class TaskManager
{
public:
    TaskManager()
    {
        srand(time(nullptr));

        Register(PrintLog);
        Register(Download);
        Register(FlushNet);
    }

    void Register(task_t p)
    {
        _tm.emplace_back(p);
    }

    int taskcode()
    {
        return rand() % _tm.size();
    }

    void Execute(int code)
    {
        if (code >= 0 && code < _tm.size())
        {
            _tm[code]();
        }
    }

private:
    vector<task_t> _tm;
};