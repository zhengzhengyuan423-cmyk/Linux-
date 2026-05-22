#pragma once
#include <semaphore.h>

namespace ThreadModule
{
    class Sem
    {
    private:
        sem_t _sem;

    public:
        explicit Sem(unsigned int sem_value = 1)
        {
            sem_init(&_sem, 0, sem_value);
        }

        ~Sem()
        {
            sem_destroy(&_sem);
        }

        void P()
        {
            sem_wait(&_sem);
        }

        void V()
        {
            sem_post(&_sem);
        }
    };
}