#ifndef CTTI_DETAIL_ERROR_HPP
#define CTTI_DETAIL_ERROR_HPP

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <chrono>
#include <ctime>

namespace ctti
{
    namespace detail
    {
        namespace error
        {
            enum class LogLevel
            {
                DEBUG,
                INFO,
                WARN,
                ERROR
            };

            class Logger
            {
            public:
                static Logger& instance()
                {
                    static Logger logger;
                    return logger;
                }

                void set_log_level(LogLevel level)
                {
                    log_level_ = level;
                }

                void set_log_file(const std::string& filename)
                {
                    if (log_file_.is_open())
                    {
                        log_file_.close();
                    }
                    log_file_.open(filename, std::ios::app);
                }

                void log(LogLevel level, const std::string& message, const char* filename = nullptr, int line = 0)
                {
                    if (level < log_level_)
                    {
                        return;
                    }

                    std::ostringstream oss;
                    
                    // Add timestamp
                    auto now = std::chrono::system_clock::now();
                    auto time_t_now = std::chrono::system_clock::to_time_t(now);
                    auto tm_now = std::localtime(&time_t_now);
                    oss << "[" << std::put_time(tm_now, "%Y-%m-%d %H:%M:%S") << "] ";
                    
                    // Add log level
                    switch (level)
                    {
                        case LogLevel::DEBUG:
                            oss << "[DEBUG] ";
                            break;
                        case LogLevel::INFO:
                            oss << "[INFO]  ";
                            break;
                        case LogLevel::WARN:
                            oss << "[WARN]  ";
                            break;
                        case LogLevel::ERROR:
                            oss << "[ERROR] ";
                            break;
                    }
                    
                    // Add file and line information if available
                    if (filename && line > 0)
                    {
                        oss << "[" << filename << ":" << line << "] ";
                    }
                    
                    // Add message
                    oss << message << std::endl;
                    
                    // Output to console
                    std::cout << oss.str();
                    
                    // Output to file if open
                    if (log_file_.is_open())
                    {
                        log_file_ << oss.str();
                        log_file_.flush();
                    }
                }

            private:
                Logger() : log_level_(LogLevel::INFO) {}
                ~Logger()
                {
                    if (log_file_.is_open())
                    {
                        log_file_.close();
                    }
                }

                Logger(const Logger&) = delete;
                Logger& operator=(const Logger&) = delete;

                LogLevel log_level_;
                std::ofstream log_file_;
            };

            // Convenience macros
            #define CTTI_LOG_DEBUG(message) ctti::detail::error::Logger::instance().log(ctti::detail::error::LogLevel::DEBUG, message, __FILE__, __LINE__)
            #define CTTI_LOG_INFO(message) ctti::detail::error::Logger::instance().log(ctti::detail::error::LogLevel::INFO, message, __FILE__, __LINE__)
            #define CTTI_LOG_WARN(message) ctti::detail::error::Logger::instance().log(ctti::detail::error::LogLevel::WARN, message, __FILE__, __LINE__)
            #define CTTI_LOG_ERROR(message) ctti::detail::error::Logger::instance().log(ctti::detail::error::LogLevel::ERROR, message, __FILE__, __LINE__)
        }
    }
}

#endif // CTTI_DETAIL_ERROR_HPP