#pragma once
#include "../Packaging_tool/tool.h"
#include <iostream>
#include <vector>

template <class T>
class RingQueue
{
public:
    RingQueue(int cap)
        : _rq(cap), _cap(cap), _p_site(0), _c_site(0), _blank_sem(cap), _exist_sem(0)
    {
    }

    void Execute(const T &task)
    {
        _blank_sem.P();
        {
            LockGuard lock(_p_mtx);
            _rq[_p_site] = task;
            _p_site++;
            _p_site %= _cap;
        }
        _exist_sem.V();
    }

    // 任务出队交付消费者
    T Pop()
    {
        T task;
        _exist_sem.P();
        {
            LockGuard lock(_c_mtx);
            task = _rq[_c_site];
            _c_site++;
            _c_site %= _cap;
        }
        _blank_sem.V();
        return task;
    }

    ~RingQueue() {}

private:
    std::vector<T> _rq;
    int _cap;

    int _p_site;
    int _c_site;

    Sem _blank_sem;
    Sem _exist_sem;

    Mutex _p_mtx;
    Mutex _c_mtx;
};