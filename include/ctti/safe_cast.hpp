#ifndef CTTI_SAFE_CAST_HPP
#define CTTI_SAFE_CAST_HPP

#include <ctti/model.hpp>
#include <ctti/detail/meta.hpp>
#include <type_traits>
#include <stdexcept>
#include <vector>

namespace ctti
{
    namespace detail
    {
        // 检查类型是否可以安全转换（无截断）
        template<typename From, typename To>
        struct is_safe_conversion : meta::bool_<
            std::is_same_v<From, To> ||
            (std::is_integral_v<From> && std::is_integral_v<To> &&
             sizeof(From) <= sizeof(To) &&
             (std::is_signed_v<From> == std::is_signed_v<To>))
        > { };
        
        // 检查多态指针转换是否安全
        template<typename From, typename To>
        struct is_safe_polymorphic_cast : meta::bool_<
            std::is_polymorphic_v<From> &&
            std::is_base_of_v<std::remove_pointer_t<To>, std::remove_pointer_t<From>>
        > { };
        
        // 转换规则存储
        template<typename From, typename To>
        struct conversion_rule { };
    }
    
    // 注册转换规则
    template<typename From, typename To, typename Func>
    struct register_conversion
    {
        static_assert(std::is_invocable_r_v<To, Func, const From&>,
                      "Conversion function must be callable with const From& and return To");
        
        static To convert(const From& value)
        {
            return Func{}(value);
        }
    };
    
    // safe_cast函数
    template<typename To, typename From>
    To safe_cast(const From& value)
    {
        // 检查是否有用户定义的转换规则
        if constexpr (meta::is_specialization_of_v<detail::conversion_rule, From, To>) {
            return detail::conversion_rule<From, To>::convert(value);
        }
        // 检查是否可以安全转换（无截断）
        else if constexpr (detail::is_safe_conversion<From, To>::value) {
            return static_cast<To>(value);
        }
        // 检查多态指针转换是否安全
        else if constexpr (std::is_pointer_v<From> && std::is_pointer_v<To> &&
                          detail::is_safe_polymorphic_cast<From, To>::value) {
            return dynamic_cast<To>(value);
        }
        // 否则禁止转换
        else {
            static_assert(false, "Unsafe conversion detected");
        }
    }
    
    // 扩展base_classes以支持模板类的继承关系解析
    template<typename T>
    struct base_classes : get_model<T>::base_classes { };
}

#endif // CTTI_SAFE_CAST_HPP
