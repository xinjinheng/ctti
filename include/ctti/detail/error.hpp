#ifndef CTTI_DETAIL_ERROR_HPP
#define CTTI_DETAIL_ERROR_HPP

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <stdexcept>
#include <chrono>
#include <ctime>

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

        inline LogLevel current_log_level = LogLevel::INFO;
        inline std::ofstream log_file;

        inline std::string log_level_to_string(LogLevel level)
        {
            switch (level)
            {
                case LogLevel::DEBUG: return "DEBUG";
                case LogLevel::INFO: return "INFO";
                case LogLevel::WARN: return "WARN";
                case LogLevel::ERROR: return "ERROR";
                default: return "UNKNOWN";
            }
        }

        inline std::string get_current_time()
        {
            auto now = std::chrono::system_clock::now();
            auto time_t = std::chrono::system_clock::to_time_t(now);
            auto tm = std::localtime(&time_t);
            
            char buffer[20];
            std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", tm);
            return std::string(buffer);
        }

        inline void log(LogLevel level, const std::string& message, const std::string& file = "", int line = 0)
        {
            if (level < current_log_level)
                return;

            std::ostringstream oss;
            oss << "[" << get_current_time() << "] [" << log_level_to_string(level) << "]";
            
            if (!file.empty() && line > 0)
                oss << " [" << file << ":" << line << "]";
            
            oss << " " << message << std::endl;
            
            std::string log_line = oss.str();
            
            // Output to console
            if (level >= LogLevel::WARN)
                std::cerr << log_line;
            else
                std::cout << log_line;
            
            // Output to file if open
            if (log_file.is_open())
                log_file << log_line;
        }

        inline void set_log_level(LogLevel level)
        {
            current_log_level = level;
        }

        inline void open_log_file(const std::string& file_path)
        {
            log_file.open(file_path, std::ios::app);
            if (!log_file.is_open())
            {
                log(LogLevel::ERROR, "Failed to open log file: " + file_path);
            }
        }

        inline void close_log_file()
        {
            if (log_file.is_open())
                log_file.close();
        }

        // Exception classes with enhanced what() information
        class ctti_exception : public std::runtime_error
        {
        public:
            ctti_exception(const std::string& message, const std::string& file = "", int line = 0)
                : std::runtime_error(message), file_(file), line_(line)
            {}

            const char* what() const noexcept override
            {
                if (what_.empty())
                {
                    std::ostringstream oss;
                    oss << std::runtime_error::what();
                    if (!file_.empty() && line_ > 0)
                        oss << " (at " << file_ << ":" << line_ << ")";
                    what_ = oss.str();
                }
                return what_.c_str();
            }

        private:
            std::string file_;
            int line_;
            mutable std::string what_;
        };

        class invalid_type_exception : public ctti_exception
        {
        public:
            invalid_type_exception(const std::string& type_name, const std::string& message, const std::string& file = "", int line = 0)
                : ctti_exception("Invalid type '" + type_name + "': " + message, file, line), type_name_(type_name)
            {}

            const std::string& type_name() const noexcept
            {
                return type_name_;
            }

        private:
            std::string type_name_;
        };

        class serialization_exception : public ctti_exception
        {
        public:
            serialization_exception(const std::string& field_path, const std::string& message, const std::string& file = "", int line = 0)
                : ctti_exception("Serialization error at '" + field_path + "': " + message, file, line), field_path_(field_path)
            {}

            const std::string& field_path() const noexcept
            {
                return field_path_;
            }

        private:
            std::string field_path_;
        };

        class symbol_mapping_exception : public ctti_exception
        {
        public:
            symbol_mapping_exception(const std::string& symbol_name, const std::string& message, const std::string& file = "", int line = 0)
                : ctti_exception("Symbol mapping error for '" + symbol_name + "': " + message, file, line), symbol_name_(symbol_name)
            {}

            const std::string& symbol_name() const noexcept
            {
                return symbol_name_;
            }

        private:
            std::string symbol_name_;
        };
    }
}

// Log macros
#define CTTI_LOG_DEBUG(message) ctti::detail::log(ctti::detail::LogLevel::DEBUG, message, __FILE__, __LINE__)
#define CTTI_LOG_INFO(message) ctti::detail::log(ctti::detail::LogLevel::INFO, message, __FILE__, __LINE__)
#define CTTI_LOG_WARN(message) ctti::detail::log(ctti::detail::LogLevel::WARN, message, __FILE__, __LINE__)
#define CTTI_LOG_ERROR(message) ctti::detail::log(ctti::detail::LogLevel::ERROR, message, __FILE__, __LINE__)

// Exception macros
#define CTTI_THROW(message) throw ctti::detail::ctti_exception(message, __FILE__, __LINE__)
#define CTTI_THROW_INVALID_TYPE(type_name, message) throw ctti::detail::invalid_type_exception(type_name, message, __FILE__, __LINE__)
#define CTTI_THROW_SERIALIZATION(field_path, message) throw ctti::detail::serialization_exception(field_path, message, __FILE__, __LINE__)
#define CTTI_THROW_SYMBOL_MAPPING(symbol_name, message) throw ctti::detail::symbol_mapping_exception(symbol_name, message, __FILE__, __LINE__)

#endif // CTTI_DETAIL_ERROR_HPP
