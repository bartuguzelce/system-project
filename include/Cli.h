#pragma once

#include <map>
#include <string>
#include <vector>

namespace sis {

// A parsed command line, e.g. "add --id 1001 --name Ali"
struct Command {
    std::string name;                            // add, list, update, delete, help
    std::map<std::string, std::string> options;  // option name (without "--") -> value

    bool has(const std::string& key) const;

    // Returns the value of a required option; throws std::invalid_argument if missing
    const std::string& get(const std::string& key) const;
};

// Parses the arguments after the program name.
// Throws std::invalid_argument for unknown commands/options or missing values.
Command parseArguments(const std::vector<std::string>& args);

// Help text shown for "help" and after usage errors
std::string usage();

}  // namespace sis
