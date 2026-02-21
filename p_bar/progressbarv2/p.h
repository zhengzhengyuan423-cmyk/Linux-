#include <stdio.h>    // printf 和 fflush
#include <unistd.h>   // usleep 
#include <string>     // string 

using namespace std;

void progress(int sum, int cut)
{
    // 1. 准备旋转光标和百分比逻辑
    string ves = "|/-\\";// 这里的 \\ 经过转义后代表一个真正的 \
    
    int num = cut * 100 / sum;

    // 2. 构造进度条字符串
    // 直接构造一个含有 num 个 '=' 的字符串，比 for 循环累加更高效
    string buff(num, '=');

    // 3. 使用 printf 格式化输出
    printf("[%-100s][%-3d%%][%c]\r", buff.c_str(), num, ves[num % 4]);

    // 4. 强制刷新缓冲区，确保实时显示
    fflush(stdout);
}
