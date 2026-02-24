#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

void test_wait() 
{
    pid_t id = fork();
    if (id == 0) 
    { 
        printf("Child PID: %d\n ", getpid());
        sleep(2);
    }
    else 
    { 
        printf("Parent wait阻塞等待 ...\n");
        pid_t rid = wait(NULL); 
        if (rid > 0)   
            printf("[Parent] 等待成功, 子进程 PID: %d\n", rid);
    }
}
void test_waitpid1() {
    pid_t id = fork();

    if (id == 0) 
    {
        printf("ChildPID: %d, 开始运行任务...\n", getpid());
        sleep(3); 
        printf("Child任务完成，准备退出，退出码设为 88\n");
        exit(88);
    }
    else 
    {
        int status = 0;
        printf("ParentPID: %d, waitpid阻塞等待%d \n", getpid(), id);

        /* waitpid 的阻塞模式：
           1. 第一个参数传入子进程 PID
           2. 第二个参数传入 status 变量的地址（输出型参数）
           3. 第三个参数设为 0，代表阻塞式等待
        */
        pid_t rid = waitpid(id, &status, 0);

        if (rid > 0) 
        {
            printf("Parent成功回收子进程 PID: %d\n", rid);

            if (WIFEXITED(status)) {
                int code = WEXITSTATUS(status); 
                printf("子进程退出状态：正常退出, 退出码: %d\n", code);
            }
            else if (WIFSIGNALED(status)) {
                int sig = WTERMSIG(status); 
                printf("子进程退出状态：被信号杀死, 信号编号: %d\n", sig);
            }
        }
    }
}

void test_waitpid2()
{
    pid_t id = fork();
    if (id == 0) {
        printf("[Child] PID:  %d  \n", getpid());
        sleep(5);
        exit(123);
    }
    else
    {
        int status = 0;
        sleep(1);
        while (1)
        {
            // WNOHANG: 若子进程未结束，立即返回 0
            pid_t rid = waitpid(id, &status, WNOHANG);

            if (rid > 0)
            { // 等待成功
                printf("[Parent] 轮询结束, 子进程退出码: %d\n", WEXITSTATUS(status));
                break;
            }
            else if (rid == 0)
            { // 子进程还在跑
                printf("[Parent] 子进程还在运行，我执行其他任务...\n");
                sleep(1);
            }
            else
            { // 出错
                perror("waitpid error");
                break;
            }
        }
    }
}

int main()
{
    test_waitpid2();
    return 0;
}
