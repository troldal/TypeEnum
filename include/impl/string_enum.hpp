//
// Created by kenne on 02-01-2026.
//

#pragma once

#include "typed_string.hpp"
#include <fixed_string.hpp>
#include <optional>
#include <stdexcept>
#include <string_view>

// Helper for overloaded lambdas
template<typename... Ts>
struct overloaded : Ts... {
    using Ts::operator()...;
};

template<typename... Ts>
overloaded(Ts...) -> overloaded<Ts...>;

struct invalid_t {};

// Helper to find the index of a fixed_string in a parameter pack
template<fixstr::basic_fixed_string Str, fixstr::basic_fixed_string... Strs>
struct StringIndex;

template<fixstr::basic_fixed_string Str, fixstr::basic_fixed_string... Strs>
struct StringIndex<Str, Str, Strs...> : std::integral_constant<std::size_t, 0> {};

template<fixstr::basic_fixed_string Str, fixstr::basic_fixed_string First, fixstr::basic_fixed_string... Strs>
struct StringIndex<Str, First, Strs...> : std::integral_constant<std::size_t, 1 + StringIndex<Str, Strs...>::value> {};

template<fixstr::basic_fixed_string Str, fixstr::basic_fixed_string... Strs>
inline constexpr std::size_t StringIndex_v = StringIndex<Str, Strs...>::value;

// Helper to check if a string is in the parameter pack
template<fixstr::basic_fixed_string Str, fixstr::basic_fixed_string... Strs>
struct StringInPack : std::false_type {};

template<fixstr::basic_fixed_string Str, fixstr::basic_fixed_string First, fixstr::basic_fixed_string... Rest>
struct StringInPack<Str, First, Rest...>
    : std::conditional_t<Str == First, std::true_type, StringInPack<Str, Rest...>> {};

template<fixstr::basic_fixed_string Str, fixstr::basic_fixed_string... Strs>
inline constexpr bool StringInPack_v = StringInPack<Str, Strs...>::value;

// Main StringEnum class - now using typed_string for type-safe string handling
template<fixstr::basic_fixed_string... Strings>
class StringEnum {
private:
    static constexpr std::size_t INVALID_INDEX = sizeof...(Strings);
    std::size_t index_ = 0; // Default to first string

    // Helper function to check if a runtime string matches any of the compile-time strings
    static constexpr std::optional<std::size_t> find_index_impl(std::string_view sv) {
        std::size_t result_idx = 0;
        std::size_t current_idx = 0;
        bool found = false;

        // Check each string in the pack using fold expression
        auto check_one = [&](auto str) {
            if (!found && sv == std::string_view(str)) {
                result_idx = current_idx;
                found = true;
            }
            ++current_idx;
        };

        (check_one(Strings), ...);

        return found ? std::optional<std::size_t>(result_idx) : std::nullopt;
    }

public:
    // Type alias to get the typed_string type for a specific string
    template<fixstr::basic_fixed_string Str>
    using Type = fixstr::typed_string<Str>;

    // Default constructor - initializes to the first string
    constexpr StringEnum() : index_(0) {
        static_assert(sizeof...(Strings) > 0, "StringEnum must have at least one string");
    }

    // Constructor from string literal
    constexpr StringEnum(const char* str) : index_(INVALID_INDEX) {
        auto idx = find_index_impl(std::string_view(str));
        if (idx) {
            index_ = *idx;
        }
    }

    // Constructor from string_view
    constexpr StringEnum(std::string_view sv) : index_(INVALID_INDEX) {
        auto idx = find_index_impl(sv);
        if (idx) {
            index_ = *idx;
        }
    }

    // Assignment from string literal
    constexpr StringEnum& operator=(const char* str) {
        auto idx = find_index_impl(std::string_view(str));
        if (idx) {
            index_ = *idx;
        } else {
            index_ = INVALID_INDEX;
        }
        return *this;
    }

    // Assignment from string_view
    constexpr StringEnum& operator=(std::string_view sv) {
        auto idx = find_index_impl(sv);
        if (idx) {
            index_ = *idx;
        } else {
            index_ = INVALID_INDEX;
        }
        return *this;
    }

    // Get the current index
    [[nodiscard]] constexpr std::size_t index() const {
        return index_;
    }

    // Check if in valid state
    [[nodiscard]] constexpr bool is_valid() const {
        return index_ < INVALID_INDEX;
    }

    // Static method to get the index of a specific string
    template<fixstr::basic_fixed_string Str>
    static constexpr std::size_t Index() {
        static_assert(StringInPack_v<Str, Strings...>, "String not in StringEnum");
        return StringIndex_v<Str, Strings...>;
    }

    // Conversion operator to std::size_t for use in switch statements
    constexpr operator std::size_t() const {
        return index_;
    }

    // Check if currently holding a specific string
    template<fixstr::basic_fixed_string Str>
    [[nodiscard]] constexpr bool is() const {
        return is_valid() && index_ == Index<Str>();
    }

    // Get the current string value as string_view (returns empty if invalid)
    [[nodiscard]] constexpr std::string_view value() const {
        if (!is_valid()) {
            return {};
        }

        std::string_view result;
        std::size_t idx = 0;
        ((idx++ == index_ ? (result = std::string_view(Strings), true) : false) || ...);
        return result;
    }

    // Mark as invalid explicitly
    constexpr void invalidate() {
        index_ = INVALID_INDEX;
    }

    // Visit with a callable that accepts specific typed_string types
    template<typename Visitor>
    constexpr decltype(auto) visit(Visitor&& visitor) const {
        if (!is_valid()) {
            return std::forward<Visitor>(visitor)(invalid_t{});
        }

        return visit_impl(std::forward<Visitor>(visitor), std::make_index_sequence<sizeof...(Strings)>{});
    }

    template<typename Visitor>
    constexpr decltype(auto) visit(Visitor&& visitor) {
        if (!is_valid()) {
            return std::forward<Visitor>(visitor)(invalid_t{});
        }

        return visit_impl(std::forward<Visitor>(visitor), std::make_index_sequence<sizeof...(Strings)>{});
    }

private:
    template<typename Visitor, std::size_t... Is>
    constexpr decltype(auto) visit_impl(Visitor&& visitor, std::index_sequence<Is...>) const {
        return visit_at_index<Visitor, Is...>(std::forward<Visitor>(visitor), index_);
    }

    template<typename Visitor, std::size_t... Is>
    constexpr decltype(auto) visit_impl(Visitor&& visitor, std::index_sequence<Is...>) {
        return visit_at_index<Visitor, Is...>(std::forward<Visitor>(visitor), index_);
    }

    template<typename Visitor, std::size_t I, std::size_t... Rest>
    constexpr decltype(auto) visit_at_index(Visitor&& visitor, std::size_t idx) const {
        if (idx == I) {
            constexpr auto str = get_string_at_index<I>();
            return std::forward<Visitor>(visitor)(fixstr::typed_string<str>{});
        }

        if constexpr (sizeof...(Rest) > 0) {
            return visit_at_index<Visitor, Rest...>(std::forward<Visitor>(visitor), idx);
        } else {
            throw std::runtime_error("Invalid index in visit");
        }
    }

    template<typename Visitor, std::size_t I, std::size_t... Rest>
    constexpr decltype(auto) visit_at_index(Visitor&& visitor, std::size_t idx) {
        if (idx == I) {
            constexpr auto str = get_string_at_index<I>();
            return std::forward<Visitor>(visitor)(fixstr::typed_string<str>{});
        }

        if constexpr (sizeof...(Rest) > 0) {
            return visit_at_index<Visitor, Rest...>(std::forward<Visitor>(visitor), idx);
        } else {
            throw std::runtime_error("Invalid index in visit");
        }
    }

    template<std::size_t I>
    static constexpr auto get_string_at_index() {
        return std::get<I>(std::tuple{Strings...});
    }
};
