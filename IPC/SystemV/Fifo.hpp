#include "common.hpp"

class Namepipe
{
public:
    string fifoname;
    Namepipe(const string &path = pathname, const string &name = "myfife")
    {
        fifoname = path + "/" + name;
        int n = mkfifo(fifoname.c_str(), gmode);
        if (n != 0)
        {
            if (n != EEXIST)
            {
                ERR_EXIT("mkfifo");
            }
        }
    }
    ~Namepipe()
    {
        int n = unlink(fifoname.c_str());
        if (n < 0)
            ERR_EXIT("unlink");
    }
};

class FileOper
{
public:
    FileOper(const string &path, const string &name, Role role)
        : _fd(-1)
    {
        _fifoname = path + "/" + name;

        if (role == Role::CREATER)
            readfile();
        else
            writefile();
    }
    void readfile()
    {
        _fd = open(_fifoname.c_str(), O_RDONLY, 0666);
        if (_fd < 0)
        {
            ERR_EXIT("open");
        }
    }
    void writefile()
    {
        _fd = open(_fifoname.c_str(), O_WRONLY);
        if (_fd < 0)
        {
            ERR_EXIT("open");
        }
    }
    bool Wait()
    {
        char c = ' ';
        int n = read(_fd, &c, sizeof(c));
        if (n > 0)
            return true;
        else
            return false;
    }
    void Wakeup()
    {
        char c;
        int n = write(_fd, &c, sizeof(c));
        if (n < 0)
            ERR_EXIT("write");
    }
    ~FileOper()
    {
        if (_fd != -1)
            close(_fd);
    }

private:
    int _fd;
    string _fifoname;
};