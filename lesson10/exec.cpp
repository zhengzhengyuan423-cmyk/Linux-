#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <string.h>

int main() {
    printf("父进程PID: %d\n\n", getpid());
    
    int status;
    pid_t pid;

    // 1. execl - 列表参数，完整路径
    printf("execl\n");
    if ((pid = fork()) == 0)
    {
        printf("子进程PID: %d\n", getpid());
        execl("/usr/bin/ls", "ls", "-a", "-l", NULL);
        exit(1);
    }
    wait(&status);
    
    // 2. execv - 数组参数，完整路径
    printf("execv\n");
    if ((pid = fork()) == 0) {
        char *argv[] = {(char*)"ls", (char*)"-a", (char*)"-l", NULL};
        execv("/usr/bin/ls", argv);
        exit(1);
    }
    wait(&status);
    
    // 3. execlp - PATH搜索，列表参数
    printf("execlp\n");
    if ((pid = fork()) == 0) {
        execlp("ls", "ls", "-a", "-l", NULL);
        exit(1);
    }
    wait(&status);
    
    // 4. execvp - PATH搜索，数组参数
    printf("execvp\n");
    if ((pid = fork()) == 0) 
    {
        char *argv[] = {(char*)"ls", (char*)"-a", (char*)"-l", NULL};
        execvp("ls", argv);
        exit(1);
    }
    wait(&status);
    
    // 5. execle - 自定义环境变量
    printf("execle\n");
    if ((pid = fork()) == 0) {
        char *env[] = {(char*)"MY_VAR=12", NULL};
        execle("/bin/sh", "sh", "-c", "env | tail -3", NULL, env);
        exit(1);
    }
    wait(&status);
    
    // 6. execvpe - PATH搜索 + 自定义环境变量
    printf("execvpe\n"); 
    if(fork() == 0)
    {
        printf("I am Child, My Pid Is: %d\n", getpid());
        sleep(1);
        char *env[] = {(char*)"a=1",(char*)"b=2",(char*)"c=3" ,NULL};

        char *const argv[] = 
        {
            (char*)"other",
            NULL
        };

        for(int i = 0; env[i]; i++)
        {
            putenv(env[i]);
        }
        extern char **environ;
        execvpe("./other", argv, environ);
        exit(1); 
    }
    wait(&status);
    
    return 0;
}  
