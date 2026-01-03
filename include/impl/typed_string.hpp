//
// Created by kenne on 02-01-2026.
//

#pragma once

#include <fixed_string.hpp>
#include <string_view>
#include <ostream>
#include <type_traits>

namespace fixstr {

// typed_string: each unique string content is a distinct type
// Unlike fixed_string which only types on character type and length,
// typed_string types on the actual string content, making "four" and "five"
// completely different types even though both have 4 characters.
template<basic_fixed_string Str>
class typed_string {
public:
    using char_type = typename decltype(Str)::value_type;
    using traits_type = typename decltype(Str)::traits_type;
    using string_view_type = std::basic_string_view<char_type, traits_type>;

    static constexpr auto size_value = Str.size();

    // Default constructor
    constexpr typed_string() noexcept = default;

    // Copy constructor
    constexpr typed_string(const typed_string&) noexcept = default;

    // Copy assignment
    constexpr typed_string& operator=(const typed_string&) noexcept = default;

    // Get the compile-time string value
    [[nodiscard]] static constexpr auto value() noexcept {
        return Str;
    }

    // Get the size
    [[nodiscard]] static constexpr std::size_t size() noexcept {
        return Str.size();
    }

    // Convert to string_view
    [[nodiscard]] static constexpr string_view_type view() noexcept {
        return string_view_type(Str.data(), Str.size());
    }

    // Implicit conversion to string_view
    [[nodiscard]] constexpr operator string_view_type() const noexcept {
        return view();
    }

    // Get raw data pointer
    [[nodiscard]] static constexpr const char_type* data() noexcept {
        return Str.data();
    }

    // Get C-string
    [[nodiscard]] static constexpr const char_type* c_str() noexcept {
        return Str.data();
    }

    // Check if empty
    [[nodiscard]] static constexpr bool empty() noexcept {
        return Str.size() == 0;
    }

    // Equality comparison (compile-time)
    template<basic_fixed_string Other>
    [[nodiscard]] static constexpr bool equals() noexcept {
        return Str == Other;
    }

    // Stream output
    friend std::basic_ostream<char_type, traits_type>&
    operator<<(std::basic_ostream<char_type, traits_type>& os, typed_string) {
        return os << view();
    }
};

// Comparison operators between typed_strings
template<basic_fixed_string Str1, basic_fixed_string Str2>
[[nodiscard]] constexpr bool operator==(typed_string<Str1>, typed_string<Str2>) noexcept {
    return Str1 == Str2;
}

template<basic_fixed_string Str1, basic_fixed_string Str2>
[[nodiscard]] constexpr bool operator!=(typed_string<Str1>, typed_string<Str2>) noexcept {
    return Str1 != Str2;
}

template<basic_fixed_string Str1, basic_fixed_string Str2>
[[nodiscard]] constexpr bool operator<(typed_string<Str1>, typed_string<Str2>) noexcept {
    return typed_string<Str1>::view() < typed_string<Str2>::view();
}

template<basic_fixed_string Str1, basic_fixed_string Str2>
[[nodiscard]] constexpr bool operator<=(typed_string<Str1>, typed_string<Str2>) noexcept {
    return typed_string<Str1>::view() <= typed_string<Str2>::view();
}

template<basic_fixed_string Str1, basic_fixed_string Str2>
[[nodiscard]] constexpr bool operator>(typed_string<Str1>, typed_string<Str2>) noexcept {
    return typed_string<Str1>::view() > typed_string<Str2>::view();
}

template<basic_fixed_string Str1, basic_fixed_string Str2>
[[nodiscard]] constexpr bool operator>=(typed_string<Str1>, typed_string<Str2>) noexcept {
    return typed_string<Str1>::view() >= typed_string<Str2>::view();
}

// Comparison with string_view
template<basic_fixed_string Str>
[[nodiscard]] constexpr bool operator==(typed_string<Str>, typename typed_string<Str>::string_view_type sv) noexcept {
    return typed_string<Str>::view() == sv;
}

template<basic_fixed_string Str>
[[nodiscard]] constexpr bool operator==(typename typed_string<Str>::string_view_type sv, typed_string<Str>) noexcept {
    return sv == typed_string<Str>::view();
}

template<basic_fixed_string Str>
[[nodiscard]] constexpr bool operator!=(typed_string<Str>, typename typed_string<Str>::string_view_type sv) noexcept {
    return typed_string<Str>::view() != sv;
}

template<basic_fixed_string Str>
[[nodiscard]] constexpr bool operator!=(typename typed_string<Str>::string_view_type sv, typed_string<Str>) noexcept {
    return sv != typed_string<Str>::view();
}

// Comparison with C-string
template<basic_fixed_string Str>
[[nodiscard]] constexpr bool operator==(typed_string<Str>, const typename typed_string<Str>::char_type* str) noexcept {
    return typed_string<Str>::view() == std::basic_string_view(str);
}

template<basic_fixed_string Str>
[[nodiscard]] constexpr bool operator==(const typename typed_string<Str>::char_type* str, typed_string<Str>) noexcept {
    return std::basic_string_view(str) == typed_string<Str>::view();
}

template<basic_fixed_string Str>
[[nodiscard]] constexpr bool operator!=(typed_string<Str>, const typename typed_string<Str>::char_type* str) noexcept {
    return typed_string<Str>::view() != std::basic_string_view(str);
}

template<basic_fixed_string Str>
[[nodiscard]] constexpr bool operator!=(const typename typed_string<Str>::char_type* str, typed_string<Str>) noexcept {
    return std::basic_string_view(str) != typed_string<Str>::view();
}

} // namespace fixstr

