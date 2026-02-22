#include <iostream>
#include <cstdio>
#include <unistd.h>

int main(int argc, char *argv[], char *env[])
{
    std::cout << "hello C++, My Pid Is: " << getpid() << std::endl;

    for(int i = 0; i < argc; i++)
    {
        printf("argv[%d]: %s\n", i, argv[i]);
    }

    printf("\n");

    int count = 0;
    
    while (environ[count] != NULL) {
        count++;
    }
    
    for (int i = count - 3; i < count; i++) {
        if (i >= 0) {  // 确保索引有效
            printf("  [%d] %s\n", i, environ[i]);
        }
    }
    return 0;
}
