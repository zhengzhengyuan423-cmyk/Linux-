#include <iostream>
#include <ctime>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/types.h>
#include <unistd.h>

int main()
{
    // 1. 生成 Key
    key_t key = ftok(".", 0x88);

    // 2. 创建共享内存 (4KB)
    int shmid = shmget(key, 4089, IPC_CREAT | 0666);
    if (shmid < 0)
    {
        perror("shmget");
        return 1;
    }

    // 3. 挂接
    void *ptr = shmat(shmid, nullptr, 0);

    // 4. 获取内核属性 (IPC_STAT)，这一步非必须。
    struct shmid_ds ds; // 定义一个输出型参数结构体
    if (shmctl(shmid, IPC_STAT, &ds) == 0)
    {
        std::cout << "内存大小: " << ds.shm_segsz << " bytes" << std::endl;
        std::cout << "当前挂接进程数: " << ds.shm_nattch << std::endl;
        printf("权限 : %o\n", ds.shm_perm.mode);
        std::cout << "最后挂接时间: " << ctime(&ds.shm_atime);
        std::cout << "创建者 PID: " << ds.shm_cpid << std::endl;
    }

    // 5. 去关联
    shmdt(ptr);

    // 6. 销毁共享内存 (IPC_RMID)
    if (shmctl(shmid, IPC_RMID, nullptr) == 0)
    {
        std::cout << "\n共享内存标记删除成功！" << std::endl;
    }

    return 0;
}