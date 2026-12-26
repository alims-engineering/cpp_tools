#pragma once

#include <algorithm>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <string>

#include <cpp_tools/retrieval/functions/size.h>
#include <cpp_tools/calculation/functions/value_width.h>

namespace cpp_tools::rendering::functions {

    // ============================================================
    // Print matrix
    // ============================================================

    template<typename T, std::size_t M, std::size_t N>
    void print_matrix(
        const T(&matrix)[M][N],
        const std::string& delimiter = ", "
    ) {
        for (std::size_t i = 0; i < M; ++i) {

            std::cout << matrix[i][0];

            for (std::size_t j = 1; j < N; ++j) {
                std::cout << delimiter << matrix[i][j];
            }

            if (i + 1 < M) {
                std::cout << '\n';
            }
        }
    }

    // ============================================================
    // Print aligned matrix
    // ============================================================

    template<class Mat>
    void print_matrix_aligned(const Mat& matrix) {

        namespace retrieval = cpp_tools::retrieval::functions;
        namespace calculation = cpp_tools::calculation::functions;

        const std::size_t M = retrieval::size(matrix);

        if (M == 0) {
            return;
        }

        const std::size_t N = retrieval::size(matrix[0]);

        std::size_t width = 0;

        // --- calculate maximum width ---
        for (std::size_t i = 0; i < M; ++i) {
            for (std::size_t j = 0; j < N; ++j) {

                width = std::max(
                    width,
                    calculation::value_width(matrix[i][j])
                );
            }
        }

        // --- print aligned matrix ---
        for (std::size_t i = 0; i < M; ++i) {

            std::cout << "[ ";

            for (std::size_t j = 0; j < N; ++j) {

                std::cout << std::setw(width) << matrix[i][j];

                if (j + 1 < N) {
                    std::cout << ", ";
                }
            }

            std::cout << " ]\n";
        }
    }

}