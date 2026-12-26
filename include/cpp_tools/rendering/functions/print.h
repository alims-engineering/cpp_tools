#pragma once

#include <cstddef>
#include <iostream>
#include <iterator>
#include <string>
#include <type_traits>
#include <utility>

namespace cpp_tools::rendering::functions {

    // ============================================================
    // Utility: Check whether T is std::string
    // ============================================================
    template<typename T>
    struct is_string
        : std::is_same<typename std::decay<T>::type, std::string> {};

    // ============================================================
    // Utility: Check whether T is a C-array
    // ============================================================
    template<typename T>
    struct is_c_array
        : std::integral_constant<bool, std::is_array<T>::value> {};

    // ============================================================
    // Utility: Check whether T supports std::begin and std::end
    // ============================================================
    template<typename T>
    class has_begin_end {

        template<typename U>
        static auto test(int) -> decltype(
            std::begin(std::declval<U&>()),
            std::end(std::declval<U&>()),
            std::true_type{}
            );

        template<typename>
        static auto test(...) -> std::false_type;

    public:
        static constexpr bool value = decltype(test<T>(0))::value;
    };

    // ============================================================
    // 1. Print scalar
    // ============================================================
    template<typename T>
    typename std::enable_if<
        !has_begin_end<T>::value &&
        !is_c_array<T>::value &&
        !is_string<T>::value
    >::type
        print(
            const T& value,
            const std::string & = ", "
        ) {
        std::cout << value;
    }

    // ============================================================
    // 2. Print string
    // ============================================================
    template<typename T>
    typename std::enable_if<is_string<T>::value>::type
        print(
            const T& value,
            const std::string & = ", "
        ) {
        std::cout << "\"" << value << "\"";
    }

    // ============================================================
    // 3. Print container
    // ============================================================
    template<typename Container>
    typename std::enable_if<
        has_begin_end<Container>::value &&
        !is_string<Container>::value
    >::type
        print(
            const Container& container,
            const std::string& delimiter = ", "
        ) {
        std::cout << "{";

        auto it = std::begin(container);
        auto end = std::end(container);

        if (it != end) {
            print(*it, delimiter);
            ++it;
        }

        for (; it != end; ++it) {
            std::cout << delimiter;
            print(*it, delimiter);
        }

        std::cout << "}";
    }

    // ============================================================
    // 4. Print C-array
    // ============================================================
    template<typename T, std::size_t N>
    void print(
        const T(&arr)[N],
        const std::string& delimiter = ", "
    ) {
        std::cout << "[";

        for (std::size_t i = 0; i < N; ++i) {

            print(arr[i], delimiter);

            if (i + 1 < N) {
                std::cout << delimiter;
            }
        }

        std::cout << "]";
    }

}