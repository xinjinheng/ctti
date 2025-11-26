#ifndef CTTI_MAP_HPP
#define CTTI_MAP_HPP

#include <ctti/symbol.hpp>
#include <ctti/detail/error.hpp>
#include <stdexcept>

namespace ctti
{

struct default_symbol_mapping_function
{
    constexpr default_symbol_mapping_function() = default;

    template<typename Source, typename SourceSymbol, typename Sink, typename SinkSymbol>
    void operator()(const Source& source, SourceSymbol, Sink& sink, SinkSymbol) const
    {
        // Get member value from source
        auto value = ctti::get_member_value<SourceSymbol>(source);
        
        // Check if member pointer is valid (if applicable)
        if constexpr (std::is_member_pointer<typename SourceSymbol::member_pointer_type>::value)
        {
            if (SourceSymbol::member_pointer() == nullptr)
            {
                CTTI_THROW_SYMBOL_MAPPING(SourceSymbol::symbol().str(), "Invalid null member pointer");
            }
        }
        
        // Set member value to sink
        if constexpr (std::is_member_pointer<typename SinkSymbol::member_pointer_type>::value)
        {
            if (SinkSymbol::member_pointer() == nullptr)
            {
                CTTI_THROW_SYMBOL_MAPPING(SinkSymbol::symbol().str(), "Invalid null member pointer");
            }
        }
        
        ctti::set_member_value<SinkSymbol>(sink, value);
    }
};

template<typename SourceSymbol, typename SinkSymbol, typename Source, typename Sink, typename Function>
void map(const Source& source, Sink& sink, const Function& function)
{
    function(source, SourceSymbol(), sink, SinkSymbol());
}

template<typename SourceSymbol, typename SinkSymbol, typename Source, typename Sink>
void map(const Source& source, Sink& sink)
{
    ctti::map<SourceSymbol, SinkSymbol>(source, sink, ctti::default_symbol_mapping_function());
}

template<typename SourceSymbol, typename SinkSymbol, typename Function = default_symbol_mapping_function>
struct symbol_mapping
{
    constexpr symbol_mapping(Function function) :
        function{function}
    {}

    Function function;

    template<typename Source, typename Sink>
    auto operator()(const Source& source, SourceSymbol, Sink& sink, SinkSymbol) const ->
        ctti::meta::void_t<decltype(std::declval<Function>()(source, SourceSymbol(), sink, SinkSymbol()))>
    {
        function(source, SourceSymbol(), sink, SinkSymbol());
    }

    template<typename Source, typename Sink>
    auto operator()(const Source& source, SourceSymbol, Sink& sink, SinkSymbol) const ->
        ctti::meta::void_t<decltype(std::declval<Function>()(ctti::get_member_value<SourceSymbol>(source), ctti::type_tag<typename SinkSymbol::template value_type<Sink>>()))>
    {
        ctti::set_member_value<SinkSymbol>(sink, function(
            ctti::get_member_value<SourceSymbol>(source),
            ctti::type_tag<typename SinkSymbol::template value_type<Sink>>()
        ));
    }
};

template<typename SourceSymbol, typename SinkSymbol, typename Function>
constexpr ctti::symbol_mapping<SourceSymbol, SinkSymbol, ctti::meta::decay_t<Function>> mapping(const Function& function)
{
    return {function};
}

template<typename SourceSymbol, typename SinkSymbol>
constexpr ctti::symbol_mapping<SourceSymbol, SinkSymbol> mapping()
{
    return {ctti::default_symbol_mapping_function()};
}

template<typename Source, typename Sink, typename... SourceSymbols, typename... SinkSymbols, typename... MappingFunctions>
void map(const Source& source, Sink& sink, const ctti::symbol_mapping<SourceSymbols, SinkSymbols, MappingFunctions>&... mapping)
{
    [](...){}((map<SourceSymbols, SinkSymbols>(source, sink, mapping), 0)...);
}

}

#endif // CTTI_MAP_HPP
