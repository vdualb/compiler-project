#pragma once

#include <cstddef>
#include <ostream>
#include <format>

struct CodeSpan {
    int col0;
    int row0;
    
    int col1;
    int row1;
};

using position_t = std::size_t;
using location_t = std::pair<std::size_t, std::size_t>;

inline std::ostream& operator<<(std::ostream& os, const CodeSpan& loc)
{
    return os << std::format("{}:{}-{}:{}", loc.row0, loc.col0, loc.row1, loc.col1);
}
