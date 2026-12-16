#include "Validator.h"

#include <algorithm>
#include <cctype>
#include <regex>
#include <stdexcept>

namespace sis {

namespace {

constexpr std::size_t kMaxIdDigits = 9;
constexpr std::size_t kMaxTextLength = 50;
constexpr std::size_t kMaxEmailLength = 100;

// Counts characters, not bytes: Turkish letters such as "ü" take 2 bytes in UTF-8
std::size_t utf8Length(const std::string& text) {
    return static_cast<std::size_t>(std::count_if(text.begin(), text.end(), [](char c) {
        return (static_cast<unsigned char>(c) & 0xC0) != 0x80;
    }));
}

bool isBlank(const std::string& text) {
    return std::all_of(text.begin(), text.end(),
                       [](char c) { return std::isspace(static_cast<unsigned char>(c)) != 0; });
}

bool hasControlCharacters(const std::string& text) {
    return std::any_of(text.begin(), text.end(),
                       [](char c) { return static_cast<unsigned char>(c) < 0x20; });
}

}  // namespace

int parseId(const std::string& text) {
    const bool allDigits = !text.empty() && std::all_of(text.begin(), text.end(), [](char c) {
        return std::isdigit(static_cast<unsigned char>(c)) != 0;
    });
    if (!allDigits || text.size() > kMaxIdDigits) {
        throw std::invalid_argument("invalid ID '" + text + "' (must be a positive whole number, max 9 digits)");
    }
    const int id = std::stoi(text);
    if (id <= 0) {
        throw std::invalid_argument("invalid ID '" + text + "' (must be greater than 0)");
    }
    return id;
}

void validateText(const std::string& option, const std::string& value) {
    if (value.empty() || isBlank(value)) {
        throw std::invalid_argument("--" + option + " must not be empty");
    }
    if (utf8Length(value) > kMaxTextLength) {
        throw std::invalid_argument("--" + option + " must be at most " +
                                    std::to_string(kMaxTextLength) + " characters");
    }
    if (hasControlCharacters(value)) {
        throw std::invalid_argument("--" + option + " contains invalid characters");
    }
}

void validateEmail(const std::string& value) {
    static const std::regex pattern(R"(^[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\.[A-Za-z]{2,}$)");
    if (value.size() > kMaxEmailLength || !std::regex_match(value, pattern)) {
        throw std::invalid_argument("invalid email '" + value + "' (expected format: name@domain.com)");
    }
}

void validateStudent(const Student& student) {
    validateText("name", student.name);
    validateText("surname", student.surname);
    validateText("dept", student.department);
    validateEmail(student.email);
}

void validateUpdate(const StudentUpdate& update) {
    if (update.empty()) {
        throw std::invalid_argument("update needs at least one of --name, --surname, --dept, --email");
    }
    if (update.name) validateText("name", *update.name);
    if (update.surname) validateText("surname", *update.surname);
    if (update.department) validateText("dept", *update.department);
    if (update.email) validateEmail(*update.email);
}

}  // namespace sis
