#pragma once

#include <optional>
#include <string>

namespace sis {

// One row of the students table
struct Student {
    int id = 0;
    std::string name;
    std::string surname;
    std::string department;
    std::string email;
};

// Fields to change in an update; fields that are not set stay unchanged
struct StudentUpdate {
    std::optional<std::string> name;
    std::optional<std::string> surname;
    std::optional<std::string> department;
    std::optional<std::string> email;

    bool empty() const { return !name && !surname && !department && !email; }
};

}  // namespace sis
