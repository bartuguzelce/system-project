#include "TextUtils.h"

#include <algorithm>

namespace sis {

std::size_t utf8Length(const std::string& text) {
    // Count every byte that is not a UTF-8 continuation byte (10xxxxxx)
    return static_cast<std::size_t>(std::count_if(text.begin(), text.end(), [](char c) {
        return (static_cast<unsigned char>(c) & 0xC0) != 0x80;
    }));
}

std::string padRight(const std::string& text, std::size_t width) {
    const std::size_t length = utf8Length(text);
    if (length >= width) {
        return text + ' ';
    }
    return text + std::string(width - length, ' ');
}

}  // namespace sis
