#ifndef CTTI_LANGUAGE_FEATURES_HPP
#define CTTI_LANGUAGE_FEATURES_HPP

#include <stdexcept>
#include "exception.hpp"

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
        // Compiler feature runtime detection
        inline void check_constexpr_pretty_function_support()
        {
#ifndef CTTI_HAS_CONSTEXPR_PRETTY_FUNCTION
            CTTI_THROW_RUNTIME_ERROR(
            "Compiler does not support constexpr __func__. "
            "Please upgrade to GCC 5.0 or later, or use a compatible compiler."
        );
#endif
        }
    }
}

#endif // CTTI_LANGUAGE_FEATURES_HPP
