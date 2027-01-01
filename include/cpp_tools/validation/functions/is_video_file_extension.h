#pragma once

#include <string_view>


namespace cpp_tools::validation::functions
{
    bool is_video_file_extension(
        std::string_view extension
    );
}