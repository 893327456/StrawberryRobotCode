#include "SELogger.h"


SELogger& SELogger::getLogger()
{
    static SELogger logger;
    return logger;
}

void SELogger::info(std::string msg)
{
    rotating_logger->info(msg);
    console_logger->info(msg);
}

void SELogger::error(std::string msg)
{
    rotating_logger->error(msg);
    console_logger->error(msg);
}

void SELogger::warn(std::string msg)
{
    rotating_logger->warn(msg);
    console_logger->warn(msg);
}

void SELogger::critical(std::string msg)
{
    rotating_logger->critical(msg);
    console_logger->critical(msg);
}

//SELogger::SELogger()
//{
//    // Create a file rotating logger with 5mb size max and 3 rotated files
//    rotating_logger = spdlog::rotating_logger_mt("SE_logger", "log_se.txt", 1048576 * 5, 3);
//
//    // set flush level
//    //rotating_logger->flush_on(spdlog::level::err);
//    rotating_logger->flush_on(spdlog::level::warn);
//    //rotating_logger->flush_on(spdlog::level::info);
//
//    
//    console_logger = spdlog::stdout_color_mt("console");
//}

SELogger::SELogger() {
    rotating_logger = spdlog::rotating_logger_mt("SE_logger", "UIlog.txt", 1048576 * 5, 3);
    console_logger = spdlog::stdout_color_mt("console");

    // 添加格式： [%Y-%m-%d %H:%M:%S.%e] [%l] [thread %t] message
    rotating_logger->set_pattern("[%Y-%m-%d %H:%M:%S.%e] [%l] [thread %t] %v");
    console_logger->set_pattern("[%Y-%m-%d %H:%M:%S.%e] [%l] [thread %t] %v");

    //rotating_logger->flush_on(spdlog::level::warn);
    rotating_logger->flush_on(spdlog::level::info);  //  改为 info，立即写入 info 日志
    spdlog::set_default_logger(rotating_logger);
}



SELogger::~SELogger()
{
}


