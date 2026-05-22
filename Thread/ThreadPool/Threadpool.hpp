#include "../Packaging_tool/tool.h"
#include "RingQueue.hpp"
using namespace std;

template <class T>
class Threadpool
{
public:
    static Threadpool<T> *GetInstance(int nums = 5, int cap = 10)
    {
        if (!_instance)
        {
            LockGuard lock(_mtx);
            if (!_instance)
            {
                _instance = new Threadpool<T>(nums, cap);
                _instance->Start();
            }
        }
        return _instance;
    }
    void Start()
    {
        if (_isrunning)
            return;
        _isrunning = true;
        _pool.reserve(_nums);
        for (int i = 0; i < _nums; i++)
        {
            _pool.emplace_back([this]()
                               { this->HandlerTask(); }, "worker-" + std::to_string(i));
        }
        for (auto &thread : _pool)
            thread.Start();
        LOG(LogLevel::INFO) << "线程池启动成功";
    }
    void Stop()
    {
        if (!_isrunning)
            return;
        _isrunning = false;
        LOG(LogLevel::INFO) << "正在关闭线程池...";
        _rq.WakeALL();
        for (auto &thread : _pool)
            thread.Join();
        LOG(LogLevel::INFO) << "所有线程已回收";
    }

    bool Enqueue(const T &task)
    {
        if (_isrunning)
        {
            _rq.Execute(task);
            return true;
        }
        else
            return false;
    }

private:
    Threadpool(int nums, int cap)
        : _isrunning(false), _rq(cap), _nums(nums)
    {
    }
    Threadpool(const Threadpool<T> &) = delete;
    Threadpool<T> &operator=(const Threadpool<T> &) = delete;

    void HandlerTask()
    {
        char name[64];
        pthread_getname_np(pthread_self(), name, sizeof(name));
        while (true)
        {
            T task;
            if (!_rq.Pop(&task))
            {
                if (!_isrunning)
                    break;
                else
                    continue;
            }
            LOG(LogLevel::DEBUG) << "线程 " << name << " 处理任务中...";
            task();
        }
        LOG(LogLevel::INFO) << "线程 " << name << " 安全退出";
    }

    atomic<bool> _isrunning;
    vector<pthread> _pool;
    RingQueue<T> _rq;
    int _nums;
    static Threadpool<T> *_instance;
    static Mutex _mtx;
};

template <class T>
Threadpool<T> *Threadpool<T>::_instance = nullptr;
template <class T>
Mutex Threadpool<T>::_mtx;