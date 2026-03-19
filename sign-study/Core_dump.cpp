#include <iostream>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>

int main()
{
    pid_t id = fork();
    if (id == 0)
    {
        sleep(1);
        int *p = nullptr;
        *p = 1234; // 野指针
        exit(0);
    }
    int status = 0;
    pid_t rid = waitpid(id, &status, 0);
    if (rid > 0)
    {
        if (WIFSIGNALED(status))
        {
            int sig = WTERMSIG(status); // 获取信号编号
            // 通过位运算提取第 7 位 (core dump 标志位)
            int core_dump_flag = (status >> 7) & 0x1;

            std::cout << "子进程被信号 " << sig << " 终止。" << std::endl;
            std::cout << "Core Dump: " << core_dump_flag << std::endl;
        }
    }
    return 0;
}