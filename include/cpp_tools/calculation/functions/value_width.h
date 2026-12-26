#pragma once

#include <cstddef>
#include <sstream>

namespace cpp_tools::calculation::functions {

    template<typename T>
    std::size_t value_width(const T& value)
    {
        std::ostringstream oss;
        oss << value;

        return oss.str().size();
    }

}