#include "Fifo.hpp"
#include "Shm.hpp"
#include <cstring>

int main()
{
    Shm shmfifo(pathname, projid, Role::USER);
    FileOper writer(".", "myfifo", Role::USER);

    char *mem = (char *)shmfifo.VirtualAddr();
    std::cout << "--- 客户端已启动，请输入消息 (输入 'quit' 退出) ---" << std::endl;
    while (true)
    {
        std::cout << "Please Enter# ";
        if (fgets(mem, gsize, stdin) == nullptr)
            break;
        mem[strlen(mem) - 1] = '\0';

        if (strcmp(mem, "quit") == 0)
            break;

        writer.Wakeup();
    }
    return 0;
}