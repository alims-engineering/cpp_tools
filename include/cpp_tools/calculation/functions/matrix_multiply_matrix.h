#pragma once

#include <cstddef>
#include <stdexcept>

#include <cpp_tools/retrieval/functions/get.h>
#include <cpp_tools/retrieval/functions/size.h>

namespace cpp_tools::calculation::functions {

    template<class MatA, class MatB, class MatC>
    void matrix_multiply_matrix(
        const MatA& A,
        const MatB& B,
        MatC& C_result
    ) {
        namespace retrieval = cpp_tools::retrieval::functions;

        const std::size_t M = retrieval::size(A);
        const std::size_t N2 = retrieval::size(B);
        const std::size_t MC = retrieval::size(C_result);

        // --- check empty matrices ---
        if (M == 0 || N2 == 0 || MC == 0) {
            throw std::invalid_argument(
                "Matrix cannot be empty."
            );
        }

        const std::size_t N =
            retrieval::size(retrieval::get(A, 0));

        const std::size_t P =
            retrieval::size(retrieval::get(B, 0));

        // --- check dimensions ---
        if (N != N2) {
            throw std::invalid_argument(
                "Matrix dimension mismatch: A(MxN) * B(NxP)."
            );
        }

        if (retrieval::size(retrieval::get(C_result, 0)) != P) {
            throw std::invalid_argument(
                "Result matrix C must have P columns."
            );
        }

        // --- calculate ---
        for (std::size_t i = 0; i < M; ++i) {

            auto& result_row = retrieval::get(C_result, i);

            // --- clear ---
            for (std::size_t j = 0; j < P; ++j) {
                result_row[j] = {};
            }

            // --- multiply ---
            for (std::size_t k = 0; k < N; ++k) {
                const auto a = retrieval::get(A, i)[k];

                for (std::size_t j = 0; j < P; ++j) {
                    result_row[j] +=
                        a * retrieval::get(B, k)[j];
                }
            }
        }
    }

}