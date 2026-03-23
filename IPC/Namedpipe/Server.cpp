#include "common.hpp"

int main()
{
    int n = mkfifo(FIFO_PATH.c_str(), MODE);
    if (n != 0)
    {
        if (n != EEXIST)
        {
            perror("创建命名管道失败");
            return 1;
        }
    }
    std::cout << "[Server] 正在等待 Client 连接..." << std::endl;
    int fd = open(FIFO_PATH.c_str(), O_RDONLY, 0666);
    if (fd < 0)
    {
        perror("open");
        return 2;
    }

    std::cout << "[Server] 信道已建立，准备接收日志。" << std::endl;
    while (true)
    {
        LogMsg msg;
        int n = read(fd, &msg, sizeof(msg));
        if (n == sizeof(msg))
        {
            std::cout << "[Log From PID:" << msg.client_pid << "]: " << msg.text << std::endl;
        }
        else if (n == 0)
        {
            std::cout << "[Server] 所有 Client 已断开，退出。" << std::endl;
            break;
        }
        else
        {
            perror("read");
            break;
        }
    }
    close(fd);
    unlink(FIFO_PATH.c_str());
}