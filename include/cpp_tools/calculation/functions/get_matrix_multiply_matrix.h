#pragma once

#include <array>
#include <cstddef>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

#include <cpp_tools/retrieval/functions/get.h>
#include <cpp_tools/retrieval/functions/size.h>
#include <cpp_tools/retrieval/traits/container_traits.h>
#include <cpp_tools/retrieval/traits/deep_value_type.h>


namespace cpp_tools::calculation::functions {

    namespace detail {

        // ============================================================
        //      Matrix result type deduction
        // ============================================================

        template<class MatA, class MatB>
        struct matrix_result;


        // ------------------------------------------------------------
        //      std::array x std::array
        // ------------------------------------------------------------

        template<
            class TA,
            std::size_t M,
            std::size_t N,
            class TB,
            std::size_t N2,
            std::size_t P
        >
        struct matrix_result<
            std::array<std::array<TA, N>, M>,
            std::array<std::array<TB, P>, N2>
        > {
            static_assert(
                N == N2,
                "Matrix dimension mismatch: "
                "columns(A) must equal rows(B)."
                );

            using value_type = std::decay_t<
                decltype(
                    std::declval<TA>()* std::declval<TB>()
                    )
            >;

            using type = std::array<
                std::array<value_type, P>,
                M
            >;
        };


        // ------------------------------------------------------------
        //      std::vector x std::vector
        // ------------------------------------------------------------

        template<
            class TA,
            class AllocA,
            class TB,
            class AllocB
        >
        struct matrix_result<
            std::vector<std::vector<TA>, AllocA>,
            std::vector<std::vector<TB>, AllocB>
        > {
            using value_type = std::decay_t<
                decltype(
                    std::declval<TA>()* std::declval<TB>()
                    )
            >;

            using type = std::vector<
                std::vector<value_type>
            >;
        };


        // ============================================================
        //      Matrix result creation
        // ============================================================

        template<class Mat>
        struct matrix_factory;


        // ------------------------------------------------------------
        //      Fixed-size matrix
        // ------------------------------------------------------------

        template<
            class T,
            std::size_t M,
            std::size_t P
        >
        struct matrix_factory<
            std::array<std::array<T, P>, M>
        > {
            using type = std::array<
                std::array<T, P>,
                M
            >;

            static type create(
                std::size_t rows,
                std::size_t columns
            ) {
                if (rows != M || columns != P) {
                    throw std::invalid_argument(
                        "Result matrix dimension mismatch."
                    );
                }

                return {};
            }
        };


        // ------------------------------------------------------------
        //      Dynamic-size matrix
        // ------------------------------------------------------------

        template<class T, class Alloc>
        struct matrix_factory<
            std::vector<std::vector<T>, Alloc>
        > {
            using type = std::vector<
                std::vector<T>,
                Alloc
            >;

            static type create(
                std::size_t rows,
                std::size_t columns
            ) {
                type result;

                result.resize(rows);

                for (auto& row : result) {
                    row.resize(columns);
                }

                return result;
            }
        };


        // ============================================================
        //      Matrix result type selection
        // ============================================================

        template<class MatC, class MatA, class MatB>
        struct select_matrix_result {
            using type = MatC;
        };


        template<class MatA, class MatB>
        struct select_matrix_result<void, MatA, MatB> {
            using type = typename matrix_result<
                MatA,
                MatB
            >::type;
        };

    }


    // ================================================================
    //      get_matrix_multiply_matrix
    // ================================================================

    template<
        class MatC = void,
        class MatA,
        class MatB
    >
    auto get_matrix_multiply_matrix(
        const MatA& A,
        const MatB& B
    ) {
        namespace retrieval = cpp_tools::retrieval::functions;
        namespace traits = cpp_tools::retrieval::traits;


        // ------------------------------------------------------------
        //      Compile-time validation
        // ------------------------------------------------------------

        static_assert(
            traits::container_traits<MatA>::is_container,
            "MatA must be a recognized container."
            );

        static_assert(
            traits::container_traits<MatB>::is_container,
            "MatB must be a recognized container."
            );

        static_assert(
            traits::container_traits<MatA>::dimensions == 2,
            "MatA must be a two-dimensional container."
            );

        static_assert(
            traits::container_traits<MatB>::dimensions == 2,
            "MatB must be a two-dimensional container."
            );


        // ------------------------------------------------------------
        //      Element types
        // ------------------------------------------------------------

        using ValueA = traits::deep_value_type_t<MatA>;
        using ValueB = traits::deep_value_type_t<MatB>;

        using ProductType = std::decay_t<
            decltype(
                std::declval<ValueA>()* std::declval<ValueB>()
                )
        >;


        // ------------------------------------------------------------
        //      Determine input dimensions
        // ------------------------------------------------------------

        const std::size_t M = retrieval::size(A);
        const std::size_t N2 = retrieval::size(B);

        if (M == 0 || N2 == 0) {
            throw std::invalid_argument(
                "Matrix cannot be empty."
            );
        }

        const std::size_t N =
            retrieval::size(retrieval::get(A, 0));

        const std::size_t P =
            retrieval::size(retrieval::get(B, 0));

        if (N == 0 || P == 0) {
            throw std::invalid_argument(
                "Matrix rows cannot be empty."
            );
        }


        // ------------------------------------------------------------
        //      Validate multiplication dimensions
        // ------------------------------------------------------------

        if (N != N2) {
            throw std::invalid_argument(
                "Matrix dimension mismatch: "
                "A(MxN) * B(NxP) requires N == rows(B)."
            );
        }


        // ------------------------------------------------------------
        //      Validate matrix A row sizes
        // ------------------------------------------------------------

        for (std::size_t i = 0; i < M; ++i) {

            if (retrieval::size(retrieval::get(A, i)) != N) {
                throw std::invalid_argument(
                    "Matrix A has inconsistent row sizes."
                );
            }

        }


        // ------------------------------------------------------------
        //      Validate matrix B row sizes
        // ------------------------------------------------------------

        for (std::size_t i = 0; i < N2; ++i) {

            if (retrieval::size(retrieval::get(B, i)) != P) {
                throw std::invalid_argument(
                    "Matrix B has inconsistent row sizes."
                );
            }

        }


        // ------------------------------------------------------------
        //      Determine result matrix type
        // ------------------------------------------------------------

        using ResultMatC = typename detail::select_matrix_result<
            MatC,
            MatA,
            MatB
        >::type;


        // ------------------------------------------------------------
        //      Create result matrix
        // ------------------------------------------------------------

        ResultMatC C_result =
            detail::matrix_factory<ResultMatC>::create(M, P);


        // ------------------------------------------------------------
        //      Validate result matrix dimensions
        // ------------------------------------------------------------

        if (retrieval::size(C_result) != M) {
            throw std::invalid_argument(
                "Result matrix must have M rows."
            );
        }

        for (std::size_t i = 0; i < M; ++i) {

            if (retrieval::size(retrieval::get(C_result, i)) != P) {
                throw std::invalid_argument(
                    "Result matrix must have P columns."
                );
            }

        }


        // ------------------------------------------------------------
        //      Matrix multiplication
        // ------------------------------------------------------------

        for (std::size_t i = 0; i < M; ++i) {

            auto& result_row = retrieval::get(C_result, i);

            const auto& a_row = retrieval::get(A, i);

            for (std::size_t k = 0; k < N; ++k) {

                const auto& a = retrieval::get(a_row, k);
                const auto& b_row = retrieval::get(B, k);

                for (std::size_t j = 0; j < P; ++j) {

                    result_row[j] += static_cast<ProductType>(
                        a * retrieval::get(b_row, j)
                        );

                }

            }

        }


        // ------------------------------------------------------------
        //      Return result
        // ------------------------------------------------------------

        return C_result;
    }

}