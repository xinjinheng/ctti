#ifndef CTTI_LANGUAGE_FEATURES_HPP
#define CTTI_LANGUAGE_FEATURES_HPP

#include <stdexcept>
#include <string>

#ifdef __cpp_variable_templates
#define CTTI_HAS_VARIABLE_TEMPLATES
#endif // __cpp_variable_templates

#define CTTI_HAS_CONSTEXPR_PRETTY_FUNCTION

#if defined(__GCC__) && __GCC__ < 5
#undef CTTI_HAS_CONSTEXPR_PRETTY_FUNCTION
#endif // GCC 4.x

#ifdef __clang__
#define CTTI_HAS_ENUM_AWARE_PRETTY_FUNCTION
#endif // __clang__

namespace ctti
{
    namespace detail
    {
        inline void check_compiler_features()
        {
            static bool checked = false;
            if (!checked)
            {
                checked = true;
                
                // Check for constexpr __func__ support
                #ifndef CTTI_HAS_CONSTEXPR_PRETTY_FUNCTION
                throw std::runtime_error(
                    "CTTI: Compiler does not support constexpr __func__. "
                    "Please use GCC 5.0 or later, Clang, or MSVC."
                );
                #endif
            }
        }
    }
}

#endif // CTTI_LANGUAGE_FEATURES_HPP
