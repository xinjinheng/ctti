#ifndef CTTI_LANGUAGE_FEATURES_HPP
#define CTTI_LANGUAGE_FEATURES_HPP

#include <stdexcept>
#include <atomic>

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
        // Compiler feature compatibility runtime detection
        inline void check_compiler_features()
        {
            static std::atomic<bool> checked(false);
            if (!checked.exchange(true))
            {
#ifdef __GCC__
                // Check for GCC version that supports constexpr __func__
                #if __GCC__ < 5
                    throw std::runtime_error("ctti: GCC version < 5 does not support constexpr __func__. Please update your compiler or use a compatible mode.");
                #endif
#endif
                // Add more compiler feature checks here as needed
            }
        }
    }
}

#endif // CTTI_LANGUAGE_FEATURES_HPP
