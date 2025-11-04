#ifndef CTTI_SAFE_CAST_HPP
#define CTTI_SAFE_CAST_HPP

#include <ctti/detail/meta.hpp>
#include <type_traits>
#include <stdexcept>

namespace ctti
{
    // 检查类型转换是否安全的辅助模板
    namespace detail
    {
        // 检查是否存在截断
        template<typename To, typename From>
        struct is_truncating_conversion : meta::bool_<
            std::is_integral_v<To> && std::is_integral_v<From> && 
            sizeof(To) < sizeof(From) && 
            (!std::is_signed_v<To> || !std::is_signed_v<From>)
        > {};
        
        // 检查是否是多态指针转换
        template<typename To, typename From>
        struct is_polymorphic_pointer_conversion : meta::bool_<
            std::is_pointer_v<To> && std::is_pointer_v<From> && 
            std::is_polymorphic_v<std::remove_pointer_t<From>> &&
            !std::is_base_of_v<std::remove_pointer_t<To>, std::remove_pointer_t<From>>
        > {};
        
        // 检查转换是否安全
        template<typename To, typename From>
        struct is_safe_conversion : meta::bool_<
            std::is_convertible_v<From, To> &&
            !is_truncating_conversion<To, From>::value &&
            !is_polymorphic_pointer_conversion<To, From>::value
        > {};
        
        // 用户定义转换规则的存储
        template<typename To, typename From>
        struct conversion_rule {};
        
        // 注册转换规则的辅助函数
        template<typename To, typename From, typename Func>
        struct register_conversion_helper
        {
            static To convert(const From& from)
            {
                return Func{}(from);
            }
        };
    }
    
    // 安全类型转换函数
    template<typename To, typename From>
    To safe_cast(const From& from)
    {
        static_assert(detail::is_safe_conversion<To, From>::value, 
            "Unsafe type conversion detected");
        
        // 优先使用用户定义的转换规则
        if constexpr (std::is_specialization_of_v<detail::conversion_rule, detail::conversion_rule<To, From>>)
        {
            return detail::conversion_rule<To, From>::convert(from);
        }
        else
        {
            // Fallback到静态转换
            return static_cast<To>(from);
        }
    }
    
    // 注册用户定义的转换规则
    template<typename To, typename From, typename Func>
    void register_conversion(Func&& func)
    {
        // 这里使用SFINAE来确保只注册一次转换规则
        static_assert(!std::is_specialization_of_v<detail::conversion_rule, detail::conversion_rule<To, From>>, 
            "Conversion rule already registered");
        
        // 注册转换规则
        using helper = detail::register_conversion_helper<To, From, Func>;
        detail::conversion_rule<To, From>::convert = &helper::convert;
    }
    
    // 检查类型转换是否安全的函数
    template<typename To, typename From>
    constexpr bool is_safe_conversion()
    {
        return detail::is_safe_conversion<To, From>::value;
    }
    
    // 检查是否存在截断的函数
    template<typename To, typename From>
    constexpr bool is_truncating_conversion()
    {
        return detail::is_truncating_conversion<To, From>::value;
    }
}

#endif // CTTI_SAFE_CAST_HPP
