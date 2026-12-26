#pragma once

#include <vector>
#include <array>
#include <type_traits>
#include <cassert>

#include <cpp_tools/retrieval/functions/get.h>
#include <cpp_tools/retrieval/functions/size.h>


namespace cpp_tools::calculation::functions {

    template<class T1, class... Ts>
    auto get_dot(const T1& vector_a, const Ts&... rest)
    {
        namespace retrieval = cpp_tools::retrieval::functions;
        
        const size_t n = retrieval::size(vector_a);

        // 运行时检查（数组会编译期检查，但容器要 runtime）
        ((retrieval::size(rest) == n ? void() : throw std::runtime_error("get_dot(): size mismatch")), ...);

        using Val = std::decay_t<decltype(retrieval::get(vector_a, 0))>;

        Val sum = Val{ 0 };

        for (size_t i = 0; i < n; ++i) {
            Val product = retrieval::get(vector_a, i);
            ((product *= retrieval::get(rest, i)), ...);   // 依次相乘
            sum += product;
        }

        return sum;
    }
} 
