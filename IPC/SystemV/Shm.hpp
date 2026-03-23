#include "common.hpp"

class Shm
{
public:
    Shm(const string &pathname, const int projid, Role role)
        : _id(-1), _shmptr(nullptr), _role(role)
    {
        key_t key = ftok(pathname.c_str(), projid);

        int flg;
        if (_role == Role::CREATER)
            flg = IPC_CREAT | IPC_EXCL | gmode;
        else
            flg = IPC_CREAT;
        _id = shmget(key, 4096, flg);
        if (_id < 0 && errno == EEXIST)
        {
            // 如果已存在，先获取旧的 ID 删掉，再重新创建
            int old_id = shmget(key, gsize, IPC_CREAT);
            shmctl(old_id, IPC_RMID, nullptr);
            _id = shmget(key, 4096, flg);
        }
        if (_id < 0)
            ERR_EXIT("shmget failed");

        _shmptr = shmat(_id, nullptr, 0);
        if (_shmptr == (void *)-1)
            ERR_EXIT("shmat");
    }

    void *VirtualAddr() { return _shmptr; }

    ~Shm()
    {
        if (_shmptr != (void *)-1)
            shmdt(_shmptr);
        if (_role == Role::CREATER)
        {
            if (shmctl(_id, IPC_RMID, nullptr) < 0)
                std::cerr << "[Warning] shmctl RMID failed" << std::endl;
            else
                std::cout << "shm deleted successfully!" << std::endl;
        }
    }

private:
    int _id;
    void *_shmptr;
    Role _role;
};