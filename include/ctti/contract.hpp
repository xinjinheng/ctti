#ifndef CTTI_CONTRACT_HPP
#define CTTI_CONTRACT_HPP

#include <ctti/model.hpp>
#include <ctti/symbol.hpp>
#include <ctti/detail/meta.hpp>
#include <type_traits>

namespace ctti
{
    // 成员契约标签
    template<typename Symbol>
    struct required { using symbol = Symbol; };
    
    template<typename Symbol>
    struct optional { using symbol = Symbol; };
    
    template<typename Symbol>
    struct forbidden { using symbol = Symbol; };
    
    namespace detail
    {
        // 检查符号是否存在于模型中
        template<typename Symbol, typename Model>
        struct symbol_exists : meta::bool_<
            meta::any_of_t<
                meta::fmap_t<
                    meta::defer<std::is_same>, 
                    meta::list<Symbol>, 
                    typename Model::symbols
                >
            >
        > {};
        
        // 递归检查类型的契约
        template<typename T, typename... Contracts>
        struct check_contract;
        
        // 终止条件
        template<typename T>
        struct check_contract<T> : meta::true_ {};
        
        // 检查必填成员
        template<typename T, typename Symbol, typename... Rest>
        struct check_contract<T, required<Symbol>, Rest...> : meta::and_t<
            symbol_exists<Symbol, get_model<T>>,
            check_contract<T, Rest...>
        >
        {
            static_assert(symbol_exists<Symbol, get_model<T>>::value, 
                "Required member missing");
        };
        
        // 检查可选成员（不强制存在）
        template<typename T, typename Symbol, typename... Rest>
        struct check_contract<T, optional<Symbol>, Rest...> : check_contract<T, Rest...> {};
        
        // 检查禁止成员
        template<typename T, typename Symbol, typename... Rest>
        struct check_contract<T, forbidden<Symbol>, Rest...> : meta::and_t<
            meta::bool_<!symbol_exists<Symbol, get_model<T>>::value>,
            check_contract<T, Rest...>
        >
        {
            static_assert(!symbol_exists<Symbol, get_model<T>>::value, 
                "Forbidden member present");
        };
    }
    
    // 成员契约主模板
    template<typename T, typename... Contracts>
    struct member_contract
    {
        static_assert(detail::check_contract<T, Contracts...>::value, 
            "Contract violation");
        
        constexpr static bool value = true;
    };
}

#endif // CTTI_CONTRACT_HPP
