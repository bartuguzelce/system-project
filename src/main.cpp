#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "Cli.h"

int main(int argc, char* argv[]) {
    const std::vector<std::string> args(argv + 1, argv + argc);

    try {
        const sis::Command cmd = sis::parseArguments(args);

        if (cmd.name == "help") {
            std::cout << sis::usage();
            return 0;
        }

        // TODO: run the command against the database (next issues)
        std::cout << "[skeleton] command '" << cmd.name << "'";
        for (const auto& [key, value] : cmd.options) {
            std::cout << " --" << key << "=" << value;
        }
        std::cout << '\n';
        return 0;
    } catch (const std::invalid_argument& e) {
        std::cerr << "Error: " << e.what() << "\n\n" << sis::usage();
        return 1;
    }
}
