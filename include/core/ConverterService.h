#pragma once

#include <string>

namespace core {

enum class FormatType {
    Json,
    Yaml,
    Toml
};

class ConverterService {
public:
    std::string convert(const std::string& input, FormatType from, FormatType to) const;
};

} // namespace core
