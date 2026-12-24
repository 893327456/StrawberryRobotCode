#include "mylog.h"

myLog::myLog()
{
    time_t nowTime;
    std::time(&nowTime);
    tm* p = localtime(&nowTime);
    char LogPath[100] = "logs/";
    char buf[30] = "";
    sprintf(buf,"%04d-%02d-%02d",p->tm_year + 1900, p->tm_mon+1,p->tm_mday);
    strcat(LogPath,buf);
    strcat(LogPath,".txt");
    bool sdf = ofs.is_open();
    ofs.open(LogPath, std::ios::app);
    bool sdf1 = ofs.is_open();
}

template <typename T>
void myLog::WriteLog(T value)
{
    time_t nowTime;
    std::time(&nowTime);
    tm* p = localtime(&nowTime); //
    char buf[10] = "";
    sprintf(buf,"%02d:%02d:%02d",p->tm_hour, p->tm_min,p->tm_sec);
    ofs << buf << ":" << value << std::endl;
}

template void myLog::WriteLog(int);
template void myLog::WriteLog(double);
template void myLog::WriteLog(std::string);
template void myLog::WriteLog(char*);

myLog::~myLog()
{
    ofs.close();
}


//static myLog log;
