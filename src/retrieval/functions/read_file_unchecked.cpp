#include <cpp_tools/retrieval/functions/read_file.h>
#include <cpp_tools/retrieval/functions/read_file_unchecked.h>

#include <fstream>
#include <istream>
#include <string>
#include <utility>


namespace {

    // ====================================
    //      internal functions
    // ====================================

    std::string read_stream_content(
        std::istream& stream
    ) {
        std::string result;

        constexpr std::streamsize buffer_size = 8192;
        char buffer[8192];

        while (stream) {

            stream.read(buffer, buffer_size);

            const std::streamsize bytes_read = stream.gcount();

            if (bytes_read > 0) {
                result.append(
                    buffer,
                    static_cast<std::size_t>(bytes_read)
                );
            }
        }

        return result;
    }

}


namespace cpp_tools::retrieval::functions {

    // ====================================
    //      public functions
    // ====================================

    bool read_file(
        const std::filesystem::path& path,
        std::string& content
    ) {
        std::ifstream file(path, std::ios::binary);

        if (!file.is_open())
            return false;

        std::string result = read_stream_content(file);

        if (!file.eof() || file.bad())
            return false;

        content = std::move(result);

        return true;
    }


    std::string read_file_unchecked(
        const std::filesystem::path& path
    ) {
        std::ifstream file(path, std::ios::binary);

        return read_stream_content(file);
    }

}