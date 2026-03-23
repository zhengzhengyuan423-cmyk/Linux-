#include "common.hpp"

int main()
{
    int fd = open(FIFO_PATH.c_str(), O_WRONLY);
    if (fd < 0)
    {
        perror("找不到文件");
        return 2;
    }

    for (int i = 0; i < 5; i++)
    {
        LogMsg msg;
        msg.client_pid = getpid();
        string s = "这是第 " + to_string(i) + " 条日志消息";
        strncpy(msg.text, s.c_str(), sizeof(msg.text));
        write(fd, &msg, sizeof(msg));
        std::cout << "[Client " << getpid() << "] 已发送日志 " << i << std::endl;
        sleep(1);
    }

    close(fd);
    return 0;
}