#include <cpp_tools/validation/functions/is_video_file_extension.h>
#include <cpp_tools/validation/constants/video_file_extensions.h>

#include <algorithm>
#include <string>
#include <string_view>


namespace cpp_tools::validation::functions
{
    bool is_video_file_extension(std::string_view extension)
    {
        // Remove the optional leading dot.
        if (!extension.empty() && extension.front() == '.')
        {
            extension.remove_prefix(1);
        }

        // Normalize the extension to lowercase.
        std::string normalized_extension(extension);

        std::transform(
            normalized_extension.begin(),
            normalized_extension.end(),
            normalized_extension.begin(),
            [](unsigned char character)
            {
                if (character >= 'A' && character <= 'Z')
                {
                    return static_cast<char>(character + ('a' - 'A'));
                }

                return static_cast<char>(character);
            }
        );

        // Check whether the extension is supported.
        return constants::video_file_extensions.contains(
            std::string_view{ normalized_extension }
        );
    }
}