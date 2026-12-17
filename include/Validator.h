#pragma once

#include <string>

#include "Student.h"

namespace sis {

// All checks throw std::invalid_argument with a message for the user.
// They run before the database is touched, so invalid input never reaches it.

// A positive whole number with at most 9 digits (fits into INTEGER)
int parseId(const std::string& text);

// Not empty, at most 50 characters, no control characters.
// "option" is the CLI option name used in the error message (e.g. "name").
void validateText(const std::string& option, const std::string& value);

// Basic format check (local@domain.tld), at most 100 characters
void validateEmail(const std::string& value);

void validateStudent(const Student& student);
void validateUpdate(const StudentUpdate& update);

}  // namespace sis
