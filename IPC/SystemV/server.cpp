#include "Fifo.hpp"
#include "Shm.hpp"

int main()
{
    Shm shmfifo(pathname, projid, Role::CREATER);
    Namepipe fifo(".", "myfifo");
    FileOper reader(".", "myfifo", Role::CREATER);
    cout << "接收端启动成功，正在接受消息..." << endl;
    char *mem = (char *)shmfifo.VirtualAddr();
    while (reader.Wait())
    {
        cout << mem << endl;
    }
    std::cout << "Server 正常结束" << std::endl;
    return 0;
}