#pragma once

#include <cpp_tools/execution/functions/for_each.h>
#include <cpp_tools/retrieval/traits/deep_value_type.h>

namespace cpp_tools::calculation::functions {

    template<typename First, typename... Rest>
    auto get_sum(
        const First& first,
        const Rest&... rest
    ) {
        using Result =
            cpp_tools::retrieval::traits::deep_value_type_t<First>;

        Result result{};

        cpp_tools::execution::functions::for_each(
            first,
            [&](const auto& value) {
                result += value;
            }
        );

        (
            cpp_tools::execution::functions::for_each(
                rest,
                [&](const auto& value) {
                    result += value;
                }
            ),
            ...
            );

        return result;
    }

}