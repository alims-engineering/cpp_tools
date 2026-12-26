#pragma once

#include <cpp_tools/retrieval/functions/get.h>

namespace cpp_tools::manipulation::functions {

    // ====================================
    //          parameters
    // ====================================
    // combination : Combination state array without repetition.
    // max_value   : Maximum allowed value in the combination.
    //               Valid values are in the range [1, max_value].
    //
    // ====================================
    //          remark
    // ====================================
    // Intended for combinations whose size is greater than max_value.
    // The caller is responsible for ensuring sufficient container capacity.

    template<class Container, class Integer>
    void next_combination_without_repetition_unchecked(
        Container& combination,
        Integer max_value
    ) {
        namespace retrieval = cpp_tools::retrieval::functions;

        retrieval::get(combination, 0)++;

        for (Integer y = 0; y < max_value; ++y) {

            if (retrieval::get(combination, y) > max_value - y) {

                retrieval::get(combination, y + 1)++;

                for (Integer y2 = y; y2 >= 0; --y2) {

                    retrieval::get(combination, y2) =
                        retrieval::get(combination, y2 + 1) + 1;
                }
            }
        }
    }

    // ====================================
    //          parameters
    // ====================================
    // combination      : Combination state array without repetition.
    // max_value        : Maximum allowed value in the combination.
    //                    Valid values are in the range [1, max_value].
    // combination_size : Number of active elements participating in
    //                    the combination generation.
    //
    // ====================================
    //          remark
    // ====================================
    // Intended for combinations whose size is less than or equal to
    // max_value.

    template<class Container, class Integer>
    void next_combination_without_repetition_unchecked(
        Container& combination,
        Integer max_value,
        Integer combination_size
    ) {
        namespace retrieval = cpp_tools::retrieval::functions;

        retrieval::get(combination, 0)++;

        for (Integer y = 0; y < combination_size; ++y) {

            if (retrieval::get(combination, y) > max_value - y) {

                retrieval::get(combination, y + 1)++;

                for (Integer y2 = y; y2 >= 0; --y2) {

                    retrieval::get(combination, y2) =
                        retrieval::get(combination, y2 + 1) + 1;
                }
            }
        }
    }

}