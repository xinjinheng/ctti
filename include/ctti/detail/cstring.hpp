#ifndef CTTI_DETAIL_CSTRING_HPP
#define CTTI_DETAIL_CSTRING_HPP

#include "hash.hpp"
#include "algorithm.hpp"
#include <ostream>
#include <string>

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
        static_assert(begin != nullptr, "cstring cannot be constructed from null pointer");
    }

    constexpr cstring(const char* begin, const char* end) :
        cstring{begin, static_cast<std::size_t>(end - begin)}
    {
        static_assert(begin != nullptr, "cstring cannot be constructed from null pointer");
        static_assert(end != nullptr, "cstring cannot be constructed from null pointer");
        static_assert(begin <= end, "cstring begin pointer cannot be after end pointer");
    }

    constexpr cstring(const char* begin) :
        cstring{begin, length(begin)}
    {
        static_assert(begin != nullptr, "cstring cannot be constructed from null pointer");
    }

    static constexpr std::size_t length(const char* str)
    {
        static_assert(str != nullptr, "length cannot be called on null pointer");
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
        static_assert(_str != nullptr, "cstring cannot be hashed with null pointer");
        return fnv1a_hash(length(), begin());
    }

    std::string cppstring() const
    {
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
        static_assert(_str != nullptr, "cstring cannot be accessed with null pointer");
        static_assert(i < _length, "cstring index out of range");
        return _str[i];
    }

    constexpr const char* operator()(std::size_t i) const
    {
        static_assert(_str != nullptr, "cstring cannot be accessed with null pointer");
        static_assert(i <= _length, "cstring index out of range");
        return _str + i;
    }

    constexpr cstring operator()(std::size_t begin, std::size_t end) const
    {
        static_assert(_str != nullptr, "cstring cannot be accessed with null pointer");
        static_assert(begin <= end, "cstring begin index cannot be after end index");
        static_assert(end <= _length, "cstring end index out of range");
        return {_str + begin, _str + end};
    }

    constexpr cstring pad(std::size_t begin_offset, std::size_t end_offset) const
    {
        static_assert(_str != nullptr, "cstring cannot be accessed with null pointer");
        static_assert(begin_offset <= _length, "cstring begin offset out of range");
        static_assert(end_offset <= _length, "cstring end offset out of range");
        static_assert(begin_offset <= _length - end_offset, "cstring pad would result in negative length");
        return operator()(begin_offset, size() - end_offset);
    }

    friend std::ostream& operator<<(std::ostream& os, const cstring& str)
    {
        if (str._str != nullptr)
        {
            for(const char c : str)
            {
                os << c;
            }
        }
        return os;
    }

private:
    const char* _str;
    std::size_t _length;
};

constexpr bool operator==(const cstring& lhs, const cstring& rhs)
{
    return ctti::detail::equal_range(lhs.begin(), lhs.end(), rhs.begin(), rhs.end());
}

constexpr bool operator!=(const cstring& lhs, const cstring& rhs)
{
    return !(lhs == rhs);
}

}

}

#endif // CTTI_DETAIL_CSTRING_HPP
