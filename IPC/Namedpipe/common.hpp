#pragma once
#include <iostream>
#include <string>
#include <cstring>
#include <cerrno>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

using namespace std;

const std::string FIFO_PATH = "./log_fifo";
const mode_t MODE = 0666;

// 定义简单的日志格式
struct LogMsg
{
    pid_t client_pid;
    char text[128];
};