#include "p.h"
double total = 1024.0;
double speed = 10.0;

void DownLoad()
{
    double current = 0;
    while(current <= total)
    {
       progress(total, current);
       usleep(300000); // 充当下载数据
       current += speed;
    }
    progress(total, total);
    printf("\ndownload %.2lfMB Done\n", current);
}

int main()
{
    DownLoad();
    return 0;
}
