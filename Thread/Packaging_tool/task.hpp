#pragma once
#include <iostream>
#include <functional>
#include <string>

class Task
{
public:
    Task() : _x(0), _y(0), _op('+') {}
    Task(int x, int y, char op) : _x(x), _y(y), _op(op) {}

    // 仿函数：t()
    void operator()()
    {
        int result = 0;
        switch (_op)
        {
        case '+':
            result = _x + _y;
            break;
        case '-':
            result = _x - _y;
            break;
        case '*':
            result = _x * _y;
            break;
        case '/':
            if (_y != 0)
                result = _x / _y;
            else
                std::cerr << "Error: Division by zero!" << std::endl;
            break;
        default:
            break;
        }
        std::cout << "任务处理完成: " << _x << _op << _y << " = " << result << std::endl;
    }

    std::string DebugString()
    {
        return std::to_string(_x) + _op + std::to_string(_y) + "=?";
    }

private:
    int _x;
    int _y;
    char _op;
};
