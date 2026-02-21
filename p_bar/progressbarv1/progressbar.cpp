#include<stdio.h>
#include<unistd.h>
#include<string>

int main()
{
    std::string buff;
    char rev[4]={'|','/','-','\\'};
    for(int i=0;i<=100;i++)
    {
        printf("[%-100s][%-3d%%][%c]\r",buff.c_str(),i,rev[i%4]);
        fflush(stdout);
        buff+="=";
        usleep(100000);
    }
    printf("\n");
    return 0;
}
