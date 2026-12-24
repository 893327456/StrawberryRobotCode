#pragma once
#include <iostream>
#include <memory>
#include "spdlog/logger.h"
#include "spdlog/spdlog.h"
#include "spdlog/sinks/rotating_file_sink.h"
#include "spdlog/sinks/stdout_color_sinks.h"


class SELogger
{
public:
    static SELogger& getLogger();
    void info(std::string msg);
    void error(std::string msg);
    void warn(std::string msg);
    void critical(std::string msg);

private:
    SELogger();                                 // ctor hidden
    SELogger(SELogger const&);                  // copy ctor hidden
    SELogger& operator=(SELogger const&);       // assign op. hidden
    ~SELogger();                                // dtor hidden
    std::shared_ptr<spdlog::logger>     rotating_logger;
    std::shared_ptr<spdlog::logger>     console_logger;
};


