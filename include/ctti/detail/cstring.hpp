#ifndef CTTI_DETAIL_CSTRING_HPP
#define CTTI_DETAIL_CSTRING_HPP

#include "hash.hpp"
#include "algorithm.hpp"
#include <ostream>
#include <string>
#include <stdexcept>

namespace ctti

{

namespace detail

{

class cstring
{
public:
    template<std::size_t N>
    constexpr cstring(const char (&str)[N]) :
        cstring{&str[0], N - 1}
    {}

    constexpr cstring(const char* begin, std::size_t length) :
        _str{begin},
        _length{length}
    {
        if (!begin && length > 0)
        {
            throw std::invalid_argument("cstring: null pointer with non-zero length");
        }
    }

    constexpr cstring(const char* begin, const char* end) :
        cstring{begin, static_cast<std::size_t>(end - begin)}
    {
        if (!begin || !end)
        {
            throw std::invalid_argument("cstring: null pointer in range");
        }
        if (end < begin)
        {
            throw std::invalid_argument("cstring: invalid range (end < begin)");
        }
    }

    constexpr cstring(const char* begin) :
        cstring{begin, length(begin)}
    {
        if (!begin)
        {
            throw std::invalid_argument("cstring: null pointer");
        }
    }

    static constexpr std::size_t length(const char* str)
    {
        if (!str)
        {
            throw std::invalid_argument("cstring::length: null pointer");
        }
        return *str ? 1 + length(str + 1) : 0;
    }

    constexpr std::size_t length() const
    {
        return _length;
    }

    constexpr std::size_t size() const
    {
        return length();
    }

    constexpr hash_t hash() const
    {
        if (!_str)
        {
            return 0; // Return safe default hash for null pointer
        }
        return fnv1a_hash(length(), begin());
    }

    std::string cppstring() const
    {
        if (!_str)
        {
            throw std::invalid_argument("cstring::cppstring: null pointer");
        }
        return {begin(), end()};
    }

    std::string str() const
    {
        return cppstring();
    }

    constexpr const char* begin() const
    {
        return _str;
    }

    constexpr const char* end() const
    {
        return _str + _length;
    }

    constexpr char operator[](std::size_t i) const
    {
        if (!_str || i >= _length)
        {
            throw std::out_of_range("cstring::operator[]: index out of range");
        }
        return _str[i];
    }

    constexpr const char* operator()(std::size_t i) const
    {
        if (!_str || i >= _length)
        {
            throw std::out_of_range("cstring::operator(): index out of range");
        }
        return _str + i;
    }

    constexpr cstring operator()(std::size_t begin, std::size_t end) const
    {
        if (!_str)
        {
            throw std::invalid_argument("cstring::operator(): null pointer");
        }
        if (begin > end || end > _length)
        {
            throw std::out_of_range("cstring::operator(): invalid range");
        }
        return {_str + begin, _str + end};
    }

    constexpr cstring pad(std::size_t begin_offset, std::size_t end_offset) const
    {
        if (begin_offset > _length || end_offset > _length - begin_offset)
        {
            throw std::out_of_range("cstring::pad: invalid offsets");
        }
        return operator()(begin_offset, size() - end_offset);
    }

    friend std::ostream& operator<<(std::ostream& os, const cstring& str)
    {
        if (str._str)
        {
            for(const char c : str)
            {
                os << c;
            }
        }
        else
        {
            os << "(null)";
        }
        return os;
    }

private:
    const char* _str;
    std::size_t _length;
};

constexpr bool operator==(const cstring& lhs, const cstring& rhs)
{
    if (!lhs.begin() && !rhs.begin())
    {
        return true;
    }
    if (!lhs.begin() || !rhs.begin())
    {
        return false;
    }
    return ctti::detail::equal_range(lhs.begin(), lhs.end(), rhs.begin(), rhs.end());
}

constexpr bool operator!=(const cstring& lhs, const cstring& rhs)
{
    return !(lhs == rhs);
}

}

}

#endif // CTTI_DETAIL_CSTRING_HPP
