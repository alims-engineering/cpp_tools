#pragma once

#include <array>
#include <cstddef>
#include <type_traits>
#include <vector>

namespace cpp_tools::retrieval::traits {

    // -------------------------------
    // Base case
    // -------------------------------
    template<typename T>
    struct deep_value_type {
        using type = std::remove_cv_t<T>;
    };

    // -------------------------------
    // C-array
    // -------------------------------
    template<typename T, std::size_t N>
    struct deep_value_type<T[N]> {
        using type = typename deep_value_type<T>::type;
    };

    // -------------------------------
    // std::array
    // -------------------------------
    template<typename T, std::size_t N>
    struct deep_value_type<std::array<T, N>> {
        using type = typename deep_value_type<T>::type;
    };

    // -------------------------------
    // std::vector
    // -------------------------------
    template<typename T>
    struct deep_value_type<std::vector<T>> {
        using type = typename deep_value_type<T>::type;
    };

    // -------------------------------
    // Helper
    // -------------------------------
    template<typename T>
    using deep_value_type_t =
        typename deep_value_type<std::remove_cv_t<T>>::type;

}