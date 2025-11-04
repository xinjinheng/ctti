#ifndef CTTI_SERIALIZATION_ADAPTER_HPP
#define CTTI_SERIALIZATION_ADAPTER_HPP

#include <ctti/model.hpp>
#include <ctti/symbol.hpp>
#include <ctti/detail/meta.hpp>
#include <ctti/name.hpp>
#include <type_traits>
#include <vector>
#include <string>
#include <sstream>

namespace ctti
{
    namespace serialization
    {
        // 格式特性概念
        namespace format
        {
            // 数值类型是否需要作为字符串输出
            template<typename Format>
            concept requires_numeric_as_string = requires { Format::numeric_as_string; };
            
            // 是否需要压缩
            template<typename Format>
            concept requires_compression = requires { Format::compression; };
        }
        
        // 序列化适配器基类
        template<typename T, typename Format>
        struct adapt
        {
            // 默认实现：抛出未实现异常
            template<typename OutputStream>
            static void serialize(const T& value, OutputStream& os)
            {
                static_assert(sizeof(T) == 0, "Serialization not implemented for this type and format");
            }
            
            template<typename InputStream>
            static void deserialize(T& value, InputStream& is)
            {
                static_assert(sizeof(T) == 0, "Deserialization not implemented for this type and format");
            }
        };
        
        // 数值类型的默认序列化实现
        template<typename Numeric, typename Format>
            requires std::is_arithmetic_v<Numeric>
        struct adapt<Numeric, Format>
        {
            template<typename OutputStream>
            static void serialize(const Numeric& value, OutputStream& os)
            {
                if constexpr (format::requires_numeric_as_string<Format>)
                {
                    os << std::to_string(value);
                }
                else
                {
                    os.write(reinterpret_cast<const char*>(&value), sizeof(value));
                }
            }
            
            template<typename InputStream>
            static void deserialize(Numeric& value, InputStream& is)
            {
                if constexpr (format::requires_numeric_as_string<Format>)
                {
                    std::string str;
                    is >> str;
                    value = std::stod(str);
                }
                else
                {
                    is.read(reinterpret_cast<char*>(&value), sizeof(value));
                }
            }
        };
        
        // 字符串类型的默认序列化实现
        template<typename Format>
        struct adapt<std::string, Format>
        {
            template<typename OutputStream>
            static void serialize(const std::string& value, OutputStream& os)
            {
                // 对于不同格式可以有不同的实现
                os << value;
            }
            
            template<typename InputStream>
            static void deserialize(std::string& value, InputStream& is)
            {
                // 对于不同格式可以有不同的实现
                is >> value;
            }
        };
        
        // 容器类型的序列化实现
        template<typename T, typename Format>
            requires std::ranges::range<T>
        struct adapt<T, Format>
        {
            template<typename OutputStream>
            static void serialize(const T& container, OutputStream& os)
            {
                // 生成constexpr长度前缀编码
                constexpr std::size_t size = std::tuple_size_v<T>;
                os.write(reinterpret_cast<const char*>(&size), sizeof(size));
                
                // 序列化每个元素
                for (const auto& element : container)
                {
                    adapt<std::decay_t<decltype(element)>, Format>::serialize(element, os);
                }
            }
            
            template<typename InputStream>
            static void deserialize(T& container, InputStream& is)
            {
                // 读取长度前缀
                std::size_t size;
                is.read(reinterpret_cast<char*>(&size), sizeof(size));
                
                // 反序列化每个元素
                container.resize(size);
                for (auto& element : container)
                {
                    adapt<std::decay_t<decltype(element)>, Format>::deserialize(element, is);
                }
            }
        };
        
        // 类类型的序列化实现
        template<typename T, typename Format>
            requires has_model<T>::value
        struct adapt<T, Format>
        {
            template<typename OutputStream>
            static void serialize(const T& value, OutputStream& os)
            {
                // 递归序列化所有成员
                serialize_members(value, os, typename get_model<T>::symbols{});
            }
            
            template<typename InputStream>
            static void deserialize(T& value, InputStream& is)
            {
                // 递归反序列化所有成员
                deserialize_members(value, is, typename get_model<T>::symbols{});
            }
            
        private:
            // 序列化成员的辅助函数
            template<typename OutputStream, typename... Symbols>
            static void serialize_members(const T& value, OutputStream& os, meta::list<Symbols...>)
            {
                (adapt<typename Symbols::template value_type<T>, Format>::serialize(
                    value.*Symbols::template get_member<T>(), os
                ), ...);
            }
            
            // 反序列化成员的辅助函数
            template<typename InputStream, typename... Symbols>
            static void deserialize_members(T& value, InputStream& is, meta::list<Symbols...>)
            {
                (adapt<typename Symbols::template value_type<T>, Format>::deserialize(
                    value.*Symbols::template get_member<T>(), is
                ), ...);
            }
        };
        
        // 自动选择最优转换路径的辅助函数
        template<typename To, typename From>
        struct best_conversion
        {
            static To convert(const From& from)
            {
                // 优先使用用户定义的转换规则
                if constexpr (std::is_convertible_v<From, To>) 
                {
                    return static_cast<To>(from);
                }
                else
                {
                    // Fallback到内置转换
                    return To(from);
                }
            }
        };
    }
}

#endif // CTTI_SERIALIZATION_ADAPTER_HPP
