#pragma once

#include <cstddef>
#include <string>

namespace sis {

// Number of characters in a UTF-8 string. Turkish letters such as "ü" take
// 2 bytes, so std::string::size() would count them twice.
std::size_t utf8Length(const std::string& text);

// Pads text with spaces to the given width in characters (UTF-8 aware),
// so table columns stay aligned for names like "Ömer Güzelce".
std::string padRight(const std::string& text, std::size_t width);

}  // namespace sis
