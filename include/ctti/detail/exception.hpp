#ifndef CTTI_DETAIL_EXCEPTION_HPP
#define CTTI_DETAIL_EXCEPTION_HPP

#include <stdexcept>
#include <string>
#include <sstream>
#include "error.hpp"

namespace ctti
{
    namespace detail
    {
        // Exception types
        class invalid_argument : public std::invalid_argument
        {
        public:
            template<typename... Args>
            invalid_argument(const char* filename, int line, Args&&... args)
                : std::invalid_argument(format_message(filename, line, std::forward<Args>(args)...))
            {}

        private:
            template<typename... Args>
            static std::string format_message(const char* filename, int line, Args&&... args)
            {
                std::ostringstream oss;
                oss << "[" << filename << ":" << line << "] ";
                (oss << ... << std::forward<Args>(args));
                std::string message = oss.str();
                CTTI_LOG_ERROR("invalid_argument: " << message);
                return message;
            }
        };

        class domain_error : public std::domain_error
        {
        public:
            template<typename... Args>
            domain_error(const char* filename, int line, Args&&... args)
                : std::domain_error(format_message(filename, line, std::forward<Args>(args)...))
            {}

        private:
            template<typename... Args>
            static std::string format_message(const char* filename, int line, Args&&... args)
            {
                std::ostringstream oss;
                oss << "[" << filename << ":" << line << "] ";
                (oss << ... << std::forward<Args>(args));
                std::string message = oss.str();
                CTTI_LOG_ERROR("domain_error: " << message);
                return message;
            }
        };

        class runtime_error : public std::runtime_error
        {
        public:
            template<typename... Args>
            runtime_error(const char* filename, int line, Args&&... args)
                : std::runtime_error(format_message(filename, line, std::forward<Args>(args)...))
            {}

        private:
            template<typename... Args>
            static std::string format_message(const char* filename, int line, Args&&... args)
            {
                std::ostringstream oss;
                oss << "[" << filename << ":" << line << "] ";
                (oss << ... << std::forward<Args>(args));
                std::string message = oss.str();
                CTTI_LOG_ERROR("runtime_error: " << message);
                return message;
            }
        };

        // Exception throwing macros
        #define CTTI_THROW_INVALID_ARGUMENT(...) throw ctti::detail::invalid_argument(__FILE__, __LINE__, __VA_ARGS__)
        #define CTTI_THROW_DOMAIN_ERROR(...) throw ctti::detail::domain_error(__FILE__, __LINE__, __VA_ARGS__)
        #define CTTI_THROW_RUNTIME_ERROR(...) throw ctti::detail::runtime_error(__FILE__, __LINE__, __VA_ARGS__)
    }
}

#endif // CTTI_DETAIL_EXCEPTION_HPP