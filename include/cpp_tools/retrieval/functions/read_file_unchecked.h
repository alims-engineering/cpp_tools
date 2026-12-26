#pragma once

#include <filesystem>
#include <string>

namespace cpp_tools::retrieval::functions {

    std::string read_file_unchecked(
        const std::filesystem::path& path
    );

}