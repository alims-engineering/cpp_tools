#pragma once

#include <string_view>
#include <unordered_set>


namespace cpp_tools::validation::constants
{
    inline const std::unordered_set<std::string_view> video_file_extensions =
    {
        "mp4",
        "m4v",
        "webm",
        "ogv",
        "ogg",
        "mov",
        "mkv",
        "avi",
        "wmv",
        "flv",
        "mpeg",
        "mpg",
        "3gp"
    };
}