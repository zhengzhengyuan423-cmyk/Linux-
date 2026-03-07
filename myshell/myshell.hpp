#ifndef MYSHELL_HPP
#define MYSHELL_HPP

#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <sstream>
#include <algorithm>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

using namespace std;

#define FORMAT "[%s@%s %s]# "
#define NONE_REDIR 0
#define INPUT_REDIR 1
#define OUTPUT_REDIR 2
#define APPEND_REDIR 3

// 全局变量声明
extern vector<string> g_args;
extern vector<string> g_env_list;
extern int redir;
extern string filename;
extern int lastcode;

string GetUserName();
string GetHostName();
string GetPwd();
string DirName(const string &pwd);
void InitEnv();
bool Cd();
void Echo();
void RedirCheck(string &cmd);
bool CommandParse(string &line);
bool CheckAndExecBuiltin();
void Execute();

#endif