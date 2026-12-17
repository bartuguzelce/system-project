#include "Cli.h"

#include <set>
#include <stdexcept>

namespace sis {

namespace {
const std::set<std::string> kCommands = {"add", "list", "update", "delete", "help"};
const std::set<std::string> kOptions = {"id", "name", "surname", "dept", "email"};
}  // namespace

bool Command::has(const std::string& key) const {
    return options.count(key) > 0;
}

const std::string& Command::get(const std::string& key) const {
    auto it = options.find(key);
    if (it == options.end()) {
        throw std::invalid_argument("missing required option --" + key);
    }
    return it->second;
}

Command parseArguments(const std::vector<std::string>& args) {
    if (args.empty()) {
        throw std::invalid_argument("no command given");
    }

    Command cmd;
    cmd.name = args[0];
    if (cmd.name == "--help" || cmd.name == "-h") {
        cmd.name = "help";
    }
    if (kCommands.count(cmd.name) == 0) {
        throw std::invalid_argument("unknown command '" + args[0] + "'");
    }

    for (std::size_t i = 1; i < args.size(); ++i) {
        const std::string& arg = args[i];
        if (arg.rfind("--", 0) != 0) {
            throw std::invalid_argument("unexpected argument '" + arg + "'");
        }
        const std::string key = arg.substr(2);
        if (kOptions.count(key) == 0) {
            throw std::invalid_argument("unknown option '" + arg + "'");
        }
        if (cmd.name == "list" || cmd.name == "help" || (cmd.name == "delete" && key != "id")) {
            throw std::invalid_argument("command '" + cmd.name + "' does not accept '" + arg + "'");
        }
        if (i + 1 >= args.size() || args[i + 1].rfind("--", 0) == 0) {
            throw std::invalid_argument("option '" + arg + "' needs a value");
        }
        if (cmd.options.count(key) > 0) {
            throw std::invalid_argument("option '" + arg + "' given more than once");
        }
        cmd.options[key] = args[++i];
    }
    return cmd;
}

std::string usage() {
    return "Usage: sis <command> [options]\n"
           "\n"
           "Commands:\n"
           "  add     --id <id> --name <name> --surname <surname> --dept <dept> --email <email>\n"
           "  list\n"
           "  update  --id <id> [--name <name>] [--surname <surname>] [--dept <dept>] [--email <email>]\n"
           "  delete  --id <id>\n"
           "  help    Show this message\n";
}

}  // namespace sis
