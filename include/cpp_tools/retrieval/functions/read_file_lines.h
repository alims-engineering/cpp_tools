#pragma once

#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

namespace cpp_tools::retrieval::functions {

    // ====================================
    //      remark
    // ====================================
    // When T is a numeric type:
    // If a line does not contain a valid number,
    // the default value (0) will be inserted.
    //
    template<typename T = std::string>
    std::vector<T> read_file_lines(
        const std::filesystem::path& path
    ) {
        std::ifstream file(path);

        std::vector<T> result;
        std::string line;

        bool is_first_line = true;

        while (std::getline(file, line)) {

            // ====================================
            // First line (UTF-8 BOM handling)
            // ====================================

            if (is_first_line) {

                if (
                    line.size() >= 3 &&
                    static_cast<unsigned char>(line[0]) == 0xEF &&
                    static_cast<unsigned char>(line[1]) == 0xBB &&
                    static_cast<unsigned char>(line[2]) == 0xBF
                    ) {
                    line.erase(0, 3);
                }

                is_first_line = false;
            }

            // ====================================
            // Convert line to target type
            // ====================================

            if constexpr (std::is_same_v<T, std::string>) {

                result.push_back(std::move(line));

            }
            else {

                std::stringstream ss(line);

                T value{};

                ss >> value;

                result.push_back(value);
            }
        }

        return result;
    }

}