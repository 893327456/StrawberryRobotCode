#ifndef MYLOG_H
#define MYLOG_H

#include <fstream>
#include <ctime>
#include <iostream>
#include <string.h>
#include <sstream>

static std::ofstream ofs;


class myLog
{
public:
    myLog();
    ~myLog();
    template <typename T>
    static void WriteLog(T value);//最好使用1+“df"+0.1可扩展兼容型


    //static std::ofstream ofs;
};

extern template void myLog::WriteLog<int>(int);
extern template void myLog::WriteLog<double>(double);
extern template void myLog::WriteLog(std::string);
extern template void myLog::WriteLog<char*>(char*);
//static myLog l;
#endif // MYLOG_H
