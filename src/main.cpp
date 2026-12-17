#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

#include <pqxx/pqxx>

#include "Cli.h"
#include "Database.h"
#include "Logger.h"
#include "Student.h"
#include "TextUtils.h"
#include "Validator.h"

namespace {

// Exit codes
constexpr int kExitOk = 0;
constexpr int kExitInvalidInput = 1;
constexpr int kExitDatabaseError = 2;
constexpr int kExitNotFound = 3;

std::unique_ptr<sis::Database> openDatabase() {
    auto db = std::make_unique<sis::Database>(sis::DbConfig::fromEnvironment());
    db->ensureSchema();
    return db;
}

// Short description of a command for the log, e.g. "add id=1001"
std::string describe(const sis::Command& cmd) {
    std::string text = cmd.name;
    if (cmd.has("id")) {
        text += " id=" + cmd.get("id");
    }
    return text;
}

void printStudents(const std::vector<sis::Student>& students) {
    if (students.empty()) {
        std::cout << "No students found.\n";
        return;
    }
    // padRight counts characters, not bytes, so Turkish names stay aligned
    std::cout << sis::padRight("ID", 8) << sis::padRight("NAME", 16) << sis::padRight("SURNAME", 16)
              << sis::padRight("DEPT", 12) << "EMAIL" << '\n';
    for (const auto& s : students) {
        std::cout << sis::padRight(std::to_string(s.id), 8) << sis::padRight(s.name, 16)
                  << sis::padRight(s.surname, 16) << sis::padRight(s.department, 12) << s.email << '\n';
    }
    std::cout << students.size() << " student(s)\n";
}

// Input is validated first; the database is opened only for valid commands
void run(const sis::Command& cmd) {
    if (cmd.name == "add") {
        sis::Student student;
        student.id = sis::parseId(cmd.get("id"));
        student.name = cmd.get("name");
        student.surname = cmd.get("surname");
        student.department = cmd.get("dept");
        student.email = cmd.get("email");
        sis::validateStudent(student);

        openDatabase()->addStudent(student);
        std::cout << "Student " << student.id << " added.\n";
    } else if (cmd.name == "list") {
        printStudents(openDatabase()->listStudents());
    } else if (cmd.name == "update") {
        const int id = sis::parseId(cmd.get("id"));
        sis::StudentUpdate update;
        if (cmd.has("name")) update.name = cmd.get("name");
        if (cmd.has("surname")) update.surname = cmd.get("surname");
        if (cmd.has("dept")) update.department = cmd.get("dept");
        if (cmd.has("email")) update.email = cmd.get("email");
        sis::validateUpdate(update);

        openDatabase()->updateStudent(id, update);
        std::cout << "Student " << id << " updated.\n";
    } else if (cmd.name == "delete") {
        const int id = sis::parseId(cmd.get("id"));
        openDatabase()->deleteStudent(id);
        std::cout << "Student " << id << " deleted.\n";
    }
}

}  // namespace

int main(int argc, char* argv[]) {
    const std::vector<std::string> args(argv + 1, argv + argc);
    std::string action = args.empty() ? "(no command)" : args[0];

    // Prints the error, logs it and returns the exit code
    auto fail = [&action](int exitCode, const std::string& message, bool showUsage) {
        std::cerr << "Error: " << message << '\n';
        if (showUsage) {
            std::cerr << '\n' << sis::usage();
        }
        sis::log(sis::LogLevel::Error, action + " FAILED: " + message);
        return exitCode;
    };

    try {
        const sis::Command cmd = sis::parseArguments(args);
        if (cmd.name == "help") {
            std::cout << sis::usage();
            return kExitOk;
        }
        action = describe(cmd);
        run(cmd);
        sis::log(sis::LogLevel::Info, action + " OK");
        return kExitOk;
    } catch (const std::invalid_argument& e) {
        return fail(kExitInvalidInput, e.what(), true);
    } catch (const sis::StudentNotFound& e) {
        return fail(kExitNotFound, e.what(), false);
    } catch (const pqxx::unique_violation&) {
        return fail(kExitDatabaseError, "a student with this ID or email already exists", false);
    } catch (const pqxx::broken_connection& e) {
        return fail(kExitDatabaseError, std::string("cannot connect to the database: ") + e.what(), false);
    } catch (const pqxx::sql_error& e) {
        return fail(kExitDatabaseError, std::string("database error: ") + e.what(), false);
    } catch (const std::exception& e) {
        return fail(kExitDatabaseError, e.what(), false);
    }
}
