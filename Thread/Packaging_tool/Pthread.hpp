#pragma once
#include <iostream>
#include <string>
#include <pthread.h>
#include <functional>

namespace ThreadModule
{
    class pthread
    {
    public:
        using func_t = std::function<void()>;
        pthread(func_t fun, std::string name = "")
            : _tid(0), _isrunning(false), _isdetach(false), _fun(fun)
        {
            _name = "t_" + name;
        }

        bool Start()
        {
            if (_isrunning)
                return false;
            int n = pthread_create(&_tid, nullptr, Routine, this);
            if (n == 0)
            {
                _isrunning = true; // 由主线程在启动成功后立即修改
                return true;
            }
            return false;
        }
        bool Cancel()
        {
            if (!_isrunning)
                return false;

            int n = pthread_cancel(_tid);
            if (n != 0)
                return false;
            else
            {
                _isrunning = false;
                return true;
            }
        }

        void Join()
        {
            if (_isrunning && !_isdetach)
            {
                pthread_join(_tid, nullptr);
                _isrunning = false;
            }
        }

        void Detach()
        {
            if (_isrunning && !_isdetach)
            {
                pthread_detach(_tid);
                _isdetach = true;
            }
        }
        std::string GetName() const { return _name; }
        ~pthread()
        {
        }

    private:
        pthread_t _tid;
        bool _isrunning;
        bool _isdetach;
        func_t _fun;
        std::string _name;
        static void *Routine(void *args)
        {
            pthread *self = static_cast<pthread *>(args);

            pthread_setname_np(self->_tid, self->GetName().c_str());
            self->_fun();

            self->_isrunning = false;
            return nullptr;
        }
    };
}