#ifndef CTTI_SERIALIZATION_ADAPTER_HPP
#define CTTI_SERIALIZATION_ADAPTER_HPP

#include <ctti/model.hpp>
#include <ctti/symbol.hpp>
#include <ctti/detail/meta.hpp>
#include <ctti/name.hpp>
#include <concepts>
#include <vector>
#include <string>
#include <sstream>
#include <type_traits>

namespace ctti
{
    namespace format
    {
        // 格式特性概念
        template<typename Format>
        concept requires_numeric_as_string = requires(Format f) {
            { f.numeric_as_string } -> std::same_as<const bool&>;
        };
        
        template<typename Format>
        concept requires_fixed_byte_length = requires(Format f) {
            { f.fixed_byte_length } -> std::same_as<const bool&>;
        };
        
        template<typename Format>
        concept requires_dictionary_compression = requires(Format f) {
            { f.dictionary_compression } -> std::same_as<const bool&>;
        };
    }
    
    namespace serialization
    {
        // 序列化适配器基类
        template<typename T, typename Format>
        struct adapt;
        
        // 数值类型的序列化适配器
        template<std::integral T, typename Format>
        struct adapt<T, Format>
        {
            static void serialize(const T& value, std::ostream& os, const Format& format)
            {
                if constexpr (format::requires_numeric_as_string<Format> && format.numeric_as_string)
                {
                    os << value;
                }
                else if constexpr (format::requires_fixed_byte_length<Format> && format.fixed_byte_length)
                {
                    os.write(reinterpret_cast<const char*>(&value), sizeof(T));
                }
                else
                {
                    // 默认行为
                    os << value;
                }
            }
        };
        
        // 字符串类型的序列化适配器
        template<typename Format>
        struct adapt<std::string, Format>
        {
            static void serialize(const std::string& value, std::ostream& os, const Format& format)
            {
                os << '"' << value << '"';
            }
        };
        
        // 容器类型的序列化适配器
        template<typename T, typename Allocator, typename Format>
        struct adapt<std::vector<T, Allocator>, Format>
        {
            static void serialize(const std::vector<T, Allocator>& container, std::ostream& os, const Format& format)
            {
                os << '[';
                
                for (const auto& element : container)
                {
                    adapt<T, Format>::serialize(element, os, format);
                    os << ',';
                }
                
                if (!container.empty())
                {
                    os.seekp(-1, std::ios::cur);
                }
                
                os << ']';
            }
        };
        
        // 类类型的序列化适配器
        template<typename T, typename Format>
            requires has_model<T>
        struct adapt<T, Format>
        {
            static void serialize(const T& obj, std::ostream& os, const Format& format)
            {
                os << '{';
                
                meta::foreach<typename get_model<T>::symbols>([&](auto symbol) {
                    using Symbol = decltype(symbol);
                    
                    os << '"' << Symbol::name() << 