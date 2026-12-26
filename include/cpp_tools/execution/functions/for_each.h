#pragma once

#include <array>
#include <cstddef>
#include <vector>

namespace cpp_tools::execution::functions {

    // -------------------------------
    // Base case: scalar
    // -------------------------------

    template<typename T, typename F>
    void for_each(T& value, F&& f) {
        f(value);
    }

    template<typename T, typename F>
    void for_each(const T& value, F&& f) {
        f(value);
    }

    // -------------------------------
    // C-array
    // -------------------------------

    template<typename T, std::size_t N, typename F>
    void for_each(T(&arr)[N], F&& f) {
        for (auto& v : arr) {
            for_each(v, f);
        }
    }

    template<typename T, std::size_t N, typename F>
    void for_each(const T(&arr)[N], F&& f) {
        for (const auto& v : arr) {
            for_each(v, f);
        }
    }

    // -------------------------------
    // std::array
    // -------------------------------

    template<typename T, std::size_t N, typename F>
    void for_each(std::array<T, N>& arr, F&& f) {
        for (auto& v : arr) {
            for_each(v, f);
        }
    }

    template<typename T, std::size_t N, typename F>
    void for_each(const std::array<T, N>& arr, F&& f) {
        for (const auto& v : arr) {
            for_each(v, f);
        }
    }

    // -------------------------------
    // std::vector
    // -------------------------------

    template<typename T, typename F>
    void for_each(std::vector<T>& arr, F&& f) {
        for (auto& v : arr) {
            for_each(v, f);
        }
    }

    template<typename T, typename F>
    void for_each(const std::vector<T>& arr, F&& f) {
        for (const auto& v : arr) {
            for_each(v, f);
        }
    }

}