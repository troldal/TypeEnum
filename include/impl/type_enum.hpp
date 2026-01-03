//
// Created by kenne on 02-01-2026.
//

#pragma once

#include <variant>
#include <type_traits>
#include <cstddef>

// Helper to find the index of a type in a parameter pack
template<typename T, typename... Ts>
struct TypeIndex;

template<typename T, typename... Ts>
struct TypeIndex<T, T, Ts...> : std::integral_constant<std::size_t, 0> {};

template<typename T, typename U, typename... Ts>
struct TypeIndex<T, U, Ts...> : std::integral_constant<std::size_t, 1 + TypeIndex<T, Ts...>::value> {};

template<typename T, typename... Ts>
inline constexpr std::size_t TypeIndex_v = TypeIndex<T, Ts...>::value;

// Main TypeEnum class
template<typename... Types>
class TypeEnum {
private:
    std::variant<Types...> variant_;

public:
    // Default constructor - initializes to the first type
    TypeEnum() : variant_(std::in_place_index<0>) {}

    // Constructor from any of the types
    template<typename T, typename = std::enable_if_t<(std::is_same_v<T, Types> || ...)>>
    TypeEnum(const T& value) : variant_(value) {}

    // Assignment from any of the types
    template<typename T, typename = std::enable_if_t<(std::is_same_v<T, Types> || ...)>>
    TypeEnum& operator=(const T& value) {
        variant_ = value;
        return *this;
    }

    // Get the current index
    std::size_t index() const {
        return variant_.index();
    }

    // Static method to get the index of a specific type
    template<typename T>
    static constexpr std::size_t Index() {
        static_assert((std::is_same_v<T, Types> || ...), "Type not in TypeEnum");
        return TypeIndex_v<T, Types...>;
    }

    // Conversion operator to std::size_t for use in switch statements
    operator std::size_t() const {
        return variant_.index();
    }

    // Check if currently holding a specific type
    template<typename T>
    bool is() const {
        return variant_.index() == Index<T>();
    }

    // Get the value as a specific type (throws if wrong type)
    template<typename T>
    T& get() {
        return std::get<T>(variant_);
    }

    template<typename T>
    const T& get() const {
        return std::get<T>(variant_);
    }

    // Get pointer to value if it's the specified type, nullptr otherwise
    template<typename T>
    T* get_if() {
        return std::get_if<T>(&variant_);
    }

    template<typename T>
    const T* get_if() const {
        return std::get_if<T>(&variant_);
    }

    // Access the underlying variant
    std::variant<Types...>& variant() {
        return variant_;
    }

    const std::variant<Types...>& variant() const {
        return variant_;
    }

    // Visit with a callable that accepts the types in the variant
    template<typename Visitor>
    constexpr decltype(auto) visit(Visitor&& visitor) const {
        return std::visit(std::forward<Visitor>(visitor), variant_);
    }

    template<typename Visitor>
    constexpr decltype(auto) visit(Visitor&& visitor) {
        return std::visit(std::forward<Visitor>(visitor), variant_);
    }
};
