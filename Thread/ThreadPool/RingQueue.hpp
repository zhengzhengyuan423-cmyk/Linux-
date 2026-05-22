#pragma once
#include "../Packaging_tool/tool.h"
#include <iostream>
#include <vector>
#include <atomic>

template <class T>
class RingQueue
{
public:
    RingQueue(int cap)
        : _rq(cap), _cap(cap), _p_site(0), _c_site(0), _blank_sem(cap), _exist_sem(0), _size(0)
    {
    }

    void Execute(const T &task)
    {
        _blank_sem.P();
        if (IsFull())
            return;
        {
            LockGuard lock(_p_mtx);
            _rq[_p_site] = task;
            _p_site++;
            _p_site %= _cap;
            _size++;
        }
        _exist_sem.V();
    }

    // 任务出队交付消费者
    bool Pop(T *out)
    {
        _exist_sem.P();
        if (IsEmpty())
            return false;
        {
            LockGuard lock(_c_mtx);
            *out = _rq[_c_site];
            _c_site++;
            _c_site %= _cap;
            _size--;
        }
        _blank_sem.V();
        return true;
    }

    void WakeALL()
    {
        for (int i = 0; i < _cap; i++)
        {
            _blank_sem.V();
            _exist_sem.V();
        }
    }

    bool IsEmpty() { return _size == 0; }
    bool IsFull() { return _size == _cap; }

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

    std::atomic<int> _size; // 原子计数器，记录真实任务数
};