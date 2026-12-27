#pragma once

#include <filesystem>
#include <string>

namespace cpp_tools::retrieval::functions {

    bool read_file(
        const std::filesystem::path& path,
        std::string& content
    );

}