//
// Created by kenne on 02-01-2026.
//

#include <strong_enum.hpp>
#include <iostream>

struct TypeOne {};
struct TypeTwo {};

template<typename... Ts>
struct overloaded : Ts... {
    using Ts::operator()...;
};

template<typename... Ts>
overloaded(Ts...) -> overloaded<Ts...>;

int main() {
    std::cout << "Hello from TypeEnum demo!" << std::endl;
    std::cout << "This is a basic C++ starter program." << std::endl;
    std::cout << std::endl;

    // Create a TypeEnum with TypeOne and TypeTwo
    using MyEnum = StrongEnum::TypeEnum<TypeOne, TypeTwo>;
    MyEnum myEnum;
    myEnum = TypeTwo{};

    // Use switch statement to determine which type is active
    std::cout << "Using switch statement:" << std::endl;
    switch (myEnum) {
    case MyEnum::IndexOf<TypeOne>():
        std::cout << "  TypeOne selected" << std::endl;
        break;
    case MyEnum::IndexOf<TypeTwo>():
        std::cout << "  TypeTwo selected" << std::endl;
        break;
    default:
        std::cout << "  Unknown type" << std::endl;
        break;
    }

    std::cout << "\nUsing visit function:" << std::endl;
    myEnum.visit(overloaded{
        [](TypeOne& t) { std::cout << "TypeOne" << std::endl; },
        [](TypeTwo& t) { std::cout << "TypeTwo" << std::endl; }
    });

    // Check type using is<T>() method
    std::cout << "\nUsing is<T>() method:" << std::endl;
    std::cout << "  Is TypeOne? " << (myEnum.is<TypeOne>() ? "yes" : "no") << std::endl;
    std::cout << "  Is TypeTwo? " << (myEnum.is<TypeTwo>() ? "yes" : "no") << std::endl;

    // Change to TypeOne
    std::cout << "\nChanging to TypeOne..." << std::endl;
    myEnum = TypeOne{};
    std::cout << "  Is TypeOne? " << (myEnum.is<TypeOne>() ? "yes" : "no") << std::endl;
    std::cout << "  Current index: " << myEnum.index() << std::endl;
    std::cout << "  TypeOne index: " << MyEnum::IndexOf<TypeOne>() << std::endl;
    std::cout << "  TypeTwo index: " << MyEnum::IndexOf<TypeTwo>() << std::endl;



    // ===== StringEnum Demo =====
    std::cout << "\n===== StringEnum Demo =====" << std::endl;

    using MyStringEnum = StrongEnum::StringEnum<"S1", "S2">;
    MyStringEnum myStringEnum;
    myStringEnum = "S1";

    // Use switch statement to determine which string is active
    std::cout << "\nUsing switch statement:" << std::endl;
    switch (myStringEnum) {
    case MyStringEnum::IndexOf<"S1">():
        std::cout << "  S1 selected" << std::endl;
        break;
    case MyStringEnum::IndexOf<"S2">():
        std::cout << "  S2 selected" << std::endl;
        break;
    default:
        std::cout << "  Unknown/Invalid string" << std::endl;
        break;
    }

    // Check string using is<>() method
    std::cout << "\nUsing is<>() method:" << std::endl;
    std::cout << "  Is S1? " << (myStringEnum.is<"S1">() ? "yes" : "no") << std::endl;
    std::cout << "  Is S2? " << (myStringEnum.is<"S2">() ? "yes" : "no") << std::endl;
    std::cout << "  Current value: \"" << myStringEnum.value() << "\"" << std::endl;

    // Change to S2
    std::cout << "\nChanging to S2..." << std::endl;
    myStringEnum = "S2";
    std::cout << "  Is S1? " << (myStringEnum.is<"S1">() ? "yes" : "no") << std::endl;
    std::cout << "  Is S2? " << (myStringEnum.is<"S2">() ? "yes" : "no") << std::endl;
    std::cout << "  Current index: " << myStringEnum.index() << std::endl;
    std::cout << "  Current value: \"" << myStringEnum.value() << "\"" << std::endl;

    // Test invalid state
    std::cout << "\nTesting invalid state:" << std::endl;
    myStringEnum = "InvalidString";
    std::cout << "  Is valid? " << (myStringEnum.is_valid() ? "yes" : "no") << std::endl;
    std::cout << "  Current value: \"" << myStringEnum.value() << "\" (empty if invalid)" << std::endl;

    // Switch with invalid state
    std::cout << "\nSwitch with invalid state:" << std::endl;
    switch (myStringEnum) {
    case MyStringEnum::IndexOf<"S1">():
        std::cout << "  S1 selected" << std::endl;
        break;
    case MyStringEnum::IndexOf<"S2">():
        std::cout << "  S2 selected" << std::endl;
        break;
    default:
        std::cout << "  Invalid state (as expected)" << std::endl;
        break;
    }

    // ===== Visit Function Demo =====
    std::cout << "\n===== Visit Function Demo =====" << std::endl;

    // Reset to valid state
    myStringEnum = "S1";

    std::cout << "\nVisiting with S1:" << std::endl;
    myStringEnum.visit(overloaded{
        [](MyStringEnum::Type<"S1"> const& s1) {
            std::cout << "  Visited S1: " << s1 << std::endl;
        },
        [](MyStringEnum::Type<"S2"> const& s2) {
            std::cout << "  Visited S2: " << s2 << std::endl;
        },
        [](auto) {
            std::cout << "  Visited invalid state!" << std::endl;
        }
    });

    // Try with S2
    std::cout << "\nVisiting with S2:" << std::endl;
    myStringEnum = "S2";
    myStringEnum.visit(overloaded{
        [](MyStringEnum::Type<"S1"> const& s1) {
            std::cout << "  Visited S1: " << s1 << std::endl;
        },
        [](MyStringEnum::Type<"S2"> const& s2) {
            std::cout << "  Visited S2: " << s2 << std::endl;
        },
        [](auto) {
            std::cout << "  Visited invalid state!" << std::endl;
        }
    });

    // Now test with invalid state
    std::cout << "\nVisiting with invalid state:" << std::endl;
    myStringEnum = "NotInEnum";
    myStringEnum.visit(overloaded{
        [](MyStringEnum::Type<"S1"> const& s1) {
            std::cout << "  Visited S1: " << s1 << std::endl;
        },
        [](MyStringEnum::Type<"S2"> const& s2) {
            std::cout << "  Visited S2: " << s2 << std::endl;
        },
        [](auto) {
            std::cout << "  Visited invalid state (as expected)!" << std::endl;
        }
    });

    // ===== typed_string Demo =====
    std::cout << "\n===== typed_string Demo =====" << std::endl;

    // typed_string makes each unique string content a distinct type
    using FourType = fixstr::typed_string<"four">;
    using FiveType = fixstr::typed_string<"five">;
    using AlsoFourType = fixstr::typed_string<"four">;

    // Demonstrate type uniqueness
    std::cout << "\nType uniqueness:" << std::endl;
    std::cout << "  'four' and 'five' are same type? "
              << (std::is_same_v<FourType, FiveType> ? "yes" : "no") << std::endl;
    std::cout << "  'four' and 'four' are same type? "
              << (std::is_same_v<FourType, AlsoFourType> ? "yes" : "no") << std::endl;

    // Create instances
    FourType four;
    FiveType five;

    std::cout << "\nString values:" << std::endl;
    std::cout << "  four: " << four << std::endl;
    std::cout << "  five: " << five << std::endl;

    // Static properties
    std::cout << "\nStatic properties:" << std::endl;
    std::cout << "  FourType::size(): " << FourType::size() << std::endl;
    std::cout << "  FiveType::size(): " << FiveType::size() << std::endl;
    std::cout << "  FourType::data(): " << FourType::data() << std::endl;
    std::cout << "  FiveType::view(): " << FiveType::view() << std::endl;

    // Compile-time equality checks
    std::cout << "\nCompile-time equality:" << std::endl;
    std::cout << "  FourType::equals<\"four\">(): "
              << (FourType::equals<"four">() ? "true" : "false") << std::endl;
    std::cout << "  FourType::equals<\"five\">(): "
              << (FourType::equals<"five">() ? "true" : "false") << std::endl;

    // Runtime comparisons
    std::cout << "\nRuntime comparisons:" << std::endl;
    std::cout << "  four == four: " << (four == four ? "true" : "false") << std::endl;
    std::cout << "  four == five: " << (four == five ? "true" : "false") << std::endl;
    std::cout << "  four == \"four\": " << (four == "four" ? "true" : "false") << std::endl;
    std::cout << "  four == \"five\": " << (four == "five" ? "true" : "false") << std::endl;

    // Template specialization example
    std::cout << "\nTemplate specialization:" << std::endl;

    auto process = []<fixstr::basic_fixed_string Str>(fixstr::typed_string<Str>) {
        constexpr fixstr::basic_fixed_string special_str = "special";
        if constexpr (Str == special_str) {
            std::cout << "  Special handling for 'special'!" << std::endl;
        } else {
            std::cout << "  Regular handling for '" << Str << "'" << std::endl;
        }
    };

    fixstr::typed_string<"special"> special;
    fixstr::typed_string<"normal"> normal;

    process(special);
    process(normal);
    process(four);

    // Use as string_view
    std::cout << "\nImplicit conversion to string_view:" << std::endl;
    auto print_sv = [](std::string_view sv) {
        std::cout << "  string_view: " << sv << std::endl;
    };
    print_sv(four);
    print_sv(five);


    return 0;
}

