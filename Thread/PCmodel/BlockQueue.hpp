#pragma once
#include "../Packaging_tool/tool.h"
#include <iostream>
#include <queue>

template <class T>
class BlockQueue
{
private:
    bool isFull() { return _cap == (int)_q.size(); }
    bool isEmpty() { return 0 == (int)_q.size(); }

public:
    BlockQueue(int cap)
        : _cap(cap), _csleep(0), _psleep(0)
    {
    }

    // 生产者产出任务入队
    void Execute(const T &task)
    {
        LockGuard lock(mutex);
        while (isFull())
        {
            _psleep++;
            _full_cond.Wait(mutex);
            _psleep--;
        }

        _q.push(task);

        // if (_csleep > 0)
        _empty_cond.Signal();
    }

    // 任务出队交付消费者
    T Pop()
    {
        LockGuard lock(mutex);
        while (isEmpty())
        {
            _csleep++;
            _empty_cond.Wait(mutex);
            _csleep--;
        }

        T task = _q.front();
        _q.pop();

        // if (_psleep > 0)
        _full_cond.Signal();

        return task;
    }

    ~BlockQueue() {}

private:
    std::queue<T> _q; // 阻塞队列容器
    int _cap;         // 队列容量
    Cond _full_cond;  // 生产者条件变量
    Cond _empty_cond; // 消费者条件变量
    Mutex mutex;      // 大锁

    // 单生产消费模型用来优化机制，多生产消费模型用来记录异常及日志
    int _csleep;
    int _psleep;
};