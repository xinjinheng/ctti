#ifndef CTTI_DETAIL_ERROR_HPP
#define CTTI_DETAIL_ERROR_HPP

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <mutex>

namespace ctti
{
    namespace detail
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
                std::lock_guard<std::mutex> lock(_mutex);
                _log_level = level;
            }

            void set_log_file(const std::string& file_path)
            {
                std::lock_guard<std::mutex> lock(_mutex);
                if (_log_file.is_open())
                {
                    _log_file.close();
                }
                _log_file.open(file_path, std::ios::out | std::ios::app);
                _use_file = true;
            }

            void set_console_output(bool enable)
            {
                std::lock_guard<std::mutex> lock(_mutex);
                _console_output = enable;
            }

            template<typename... Args>
            void debug(const std::string& file, int line, const Args&... args)
            {
                log(LogLevel::DEBUG, file, line, args...);
            }

            template<typename... Args>
            void info(const std::string& file, int line, const Args&... args)
            {
                log(LogLevel::INFO, file, line, args...);
            }

            template<typename... Args>
            void warn(const std::string& file, int line, const Args&... args)
            {
                log(LogLevel::WARN, file, line, args...);
            }

            template<typename... Args>
            void error(const std::string& file, int line, const Args&... args)
            {
                log(LogLevel::ERROR, file, line, args...);
            }

        private:
            Logger() : _log_level(LogLevel::INFO), _console_output(true), _use_file(false)
            {
            }

            ~Logger()
            {
                if (_log_file.is_open())
                {
                    _log_file.close();
                }
            }

            Logger(const Logger&) = delete;
            Logger& operator=(const Logger&) = delete;

            std::string level_to_string(LogLevel level)
            {
                switch (level)
                {
                    case LogLevel::DEBUG:
                        return "DEBUG";
                    case LogLevel::INFO:
                        return "INFO";
                    case LogLevel::WARN:
                        return "WARN";
                    case LogLevel::ERROR:
                        return "ERROR";
                    default:
                        return "UNKNOWN";
                }
            }

            template<typename T>
            void format_argument(std::ostringstream& oss, const T& arg)
            {
                oss << arg;
            }

            template<typename T, typename... Args>
            void format_argument(std::ostringstream& oss, const T& arg, const Args&... args)
            {
                oss << arg;
                format_argument(oss, args...);
            }

            template<typename... Args>
            void log(LogLevel level, const std::string& file, int line, const Args&... args)
            {
                std::lock_guard<std::mutex> lock(_mutex);
                
                if (level < _log_level)
                {
                    return;
                }
                
                std::ostringstream oss;
                oss << "[" << level_to_string(level) << "] "
                    << file << ":" << line << " - ";
                
                format_argument(oss, args...);
                
                std::string message = oss.str();
                
                if (_console_output)
                {
                    if (level >= LogLevel::ERROR)
                    {
                        std::cerr << message << std::endl;
                    }
                    else
                    {
                        std::cout << message << std::endl;
                    }
                }
                
                if (_use_file && _log_file.is_open())
                {
                    _log_file << message << std::endl;
                }
            }

            LogLevel _log_level;
            bool _console_output;
            bool _use_file;
            std::ofstream _log_file;
            std::mutex _mutex;
        };

        // Helper macros for logging
        #define CTTI_LOG_DEBUG(...) ctti::detail::Logger::instance().debug(__FILE__, __LINE__, __VA_ARGS__)
        #define CTTI_LOG_INFO(...) ctti::detail::Logger::instance().info(__FILE__, __LINE__, __VA_ARGS__)
        #define CTTI_LOG_WARN(...) ctti::detail::Logger::instance().warn(__FILE__, __LINE__, __VA_ARGS__)
        #define CTTI_LOG_ERROR(...) ctti::detail::Logger::instance().error(__FILE__, __LINE__, __VA_ARGS__)

        // Exception base class with enhanced what() information
        class ctti_exception : public std::exception
        {
        public:
            ctti_exception(const std::string& message, const std::string& file, int line)
                : _message(message), _file(file), _line(line)
            {
                std::ostringstream oss;
                oss << message << " (" << file << ":" << line << ")";
                _what = oss.str();
            }

            const char* what() const noexcept override
            {
                return _what.c_str();
            }

            const std::string& message() const
            {
                return _message;
            }

            const std::string& file() const
            {
                return _file;
            }

            int line() const
            {
                return _line;
            }

        private:
            std::string _message;
            std::string _file;
            int _line;
            std::string _what;
        };

        // Helper macro for throwing ctti exceptions
        #define CTTI_THROW_EXCEPTION(type, message) throw type(message, __FILE__, __LINE__)

        // Unified exception throwing macro for consistent behavior across compilers
        #ifdef _MSC_VER
        #define CTTI_THROW(type, message) do { \
            CTTI_LOG_ERROR("Throwing exception: ", message); \
            CTTI_THROW_EXCEPTION(type, message); \
        } while(0)
        #else
        #define CTTI_THROW(type, message) do { \
            CTTI_LOG_ERROR("Throwing exception: ", message); \
            CTTI_THROW_EXCEPTION(type, message); \
        } while(0)
        #endif
    }
}

#endif // CTTI_DETAIL_ERROR_HPP