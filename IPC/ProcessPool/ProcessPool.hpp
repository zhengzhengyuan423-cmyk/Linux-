#ifndef __PROCESS_POOL_HPP__
#define __PROCESS_POOL_HPP__

#include <iostream>
#include <cstdlib> // stdlib.h stdio.h -> cstdlib cstdio
#include <vector>
#include <unistd.h>
#include <string>
#include <sys/wait.h>
#include "task.hpp"

using namespace std;

// 先描述（定义信道）
class Channel
{
public:
    Channel(int wfd, pid_t subpid, int id) // id相当于信道编号
        : _wfd(wfd), _subpid(subpid)
    {
        _name = "Channel-" + std::to_string(id) + "(FD:" + std::to_string(_wfd) + ")";
    }

    void Sendtask(int code) { write(_wfd, &code, sizeof(code)); }
    // 给子进程发送任务时，需要父进程在管道中写入任务编号

    void Close() { close(_wfd); }
    // 关闭该父进程的写端
    // 问题1：子进程的读端在哪里关？

    void Wait() { waitpid(_subpid, nullptr, 0); }
    // 等待回收子进程

    string Name() { return _name; }

private:
    int _wfd;      // 找到想要信道的重要标志
    pid_t _subpid; // 该信道对应的子进程pid
    string _name;
};

class ProcessPool
{
public:
    ProcessPool(int num) : _process_num(num), _next(0) {}

    void SubProcessWork()
    {
        // 问题2：这是纯工作逻辑，它是如何确保我能找到想要的信道呢？
        while (true)
        {
            int task_code = 0;
            int n = read(STDIN_FILENO, &task_code, sizeof(task_code));
            // 此时的task_code变为对应的任务号，我们已经把读端重定向到STDIN_FILENO了
            if (n == sizeof(task_code))
            {
                _tm.Execute(task_code); // 执行任务
            }
            else if (n == 0)
            {
                cout << "检测到读取至文件末尾，程序退出" << endl;
                break;
            }
            else
            {
                perror("读取错误");
            }
        }
    }

    bool InitAndStart()
    {
        vector<int> master_write_fds;
        for (int i = 0; i < _process_num; i++)
        {
            int pipefd[2];
            pipe(pipefd);
            pid_t id = fork();
            if (id == 0)
            {
                for (auto e : master_write_fds)
                    close(e);
                // 问题3：master_write_fds是什么，为什么要这么干
                close(pipefd[1]);
                dup2(pipefd[0], STDIN_FILENO);
                // 问题4：这里将读端重定向到STDIN_FILENO有什么好处
                close(pipefd[0]);
                // 重定向后关闭读端，但此时的计数不为0
                SubProcessWork();
                exit(0);
            }
            else if (id > 0)
            {
                close(pipefd[0]); // 父进程不需要读
                _channels.emplace_back(pipefd[1], id, i);
                // 每创建一个子进程，都需要把它添加到管理链表中
                // 而有了pipefd[1]与id，我就能精准找到信道并传输

                master_write_fds.emplace_back(pipefd[1]);
            }
            else
            {
                perror("子进程创建异常");
                return false;
            }
        }
        return true;
    }

    void DispatchTasks(int count)
    {
        for (int i = 0; i < count; i++)
        {
            int code = _tm.taskcode();
            _next = (_next + 1) % _channels.size();
            // 选择信道
            Channel &c = _channels[_next];
            cout << "[Master] 指派任务 " << code << " 给 " << c.Name() << endl;
            c.Sendtask(code);
            sleep(1);
        }
    }

    void Quit()
    {
        for (auto &c : _channels)
            c.Close();
        // 在这个过程中子进程仍然再执行任务
        for (auto &c : _channels)
            c.Wait();

        cout << "进程池已平稳关闭并回收。" << endl;
    }

private:
    int _process_num;               // 创建的进程数量，即有几个信道
    std::vector<Channel> _channels; // 再组织，将所有信道添加在一个数组里，这样父进程才能控制子进程
    TaskManager _tm;                // 任务管理器
    int _next;                      // 轮询编号
};

#endif