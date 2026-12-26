#pragma once

#include <cstddef>

namespace cpp_tools::retrieval::functions {

    // ====================================
    //      explanation
    // ====================================
    // Provides generic size access for containers and C-style arrays.
    //
    // ====================================
    //      parameters
    // ====================================
    // container : Container that provides a size() member function.
    //

    template<class Container>
    constexpr auto size(
        const Container& container
    ) noexcept(noexcept(container.size())) {
        return container.size();
    }

    template<class T, std::size_t N>
    constexpr std::size_t size(
        const T(&array)[N]
    ) noexcept {
        return N;
    }

}