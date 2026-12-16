#include <iomanip>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

#include <pqxx/pqxx>

#include "Cli.h"
#include "Database.h"
#include "Student.h"

namespace {

// Exit codes
constexpr int kExitOk = 0;
constexpr int kExitInvalidInput = 1;
constexpr int kExitDatabaseError = 2;
constexpr int kExitNotFound = 3;

int parseId(const std::string& text) {
    try {
        std::size_t pos = 0;
        const int id = std::stoi(text, &pos);
        if (pos == text.size()) {
            return id;
        }
    } catch (const std::exception&) {
        // handled below
    }
    throw std::invalid_argument("invalid ID '" + text + "' (must be a whole number)");
}

std::unique_ptr<sis::Database> openDatabase() {
    auto db = std::make_unique<sis::Database>(sis::DbConfig::fromEnvironment());
    db->ensureSchema();
    return db;
}

void printStudents(const std::vector<sis::Student>& students) {
    if (students.empty()) {
        std::cout << "No students found.\n";
        return;
    }
    std::cout << std::left << std::setw(8) << "ID" << std::setw(16) << "NAME" << std::setw(16)
              << "SURNAME" << std::setw(12) << "DEPT" << "EMAIL" << '\n';
    for (const auto& s : students) {
        std::cout << std::left << std::setw(8) << s.id << std::setw(16) << s.name << std::setw(16)
                  << s.surname << std::setw(12) << s.department << s.email << '\n';
    }
    std::cout << students.size() << " student(s)\n";
}

// Input is checked first, the database is opened only for valid commands
int run(const sis::Command& cmd) {
    if (cmd.name == "add") {
        sis::Student student;
        student.id = parseId(cmd.get("id"));
        student.name = cmd.get("name");
        student.surname = cmd.get("surname");
        student.department = cmd.get("dept");
        student.email = cmd.get("email");

        openDatabase()->addStudent(student);
        std::cout << "Student " << student.id << " added.\n";
    } else if (cmd.name == "list") {
        printStudents(openDatabase()->listStudents());
    } else if (cmd.name == "update") {
        const int id = parseId(cmd.get("id"));
        sis::StudentUpdate update;
        if (cmd.has("name")) update.name = cmd.get("name");
        if (cmd.has("surname")) update.surname = cmd.get("surname");
        if (cmd.has("dept")) update.department = cmd.get("dept");
        if (cmd.has("email")) update.email = cmd.get("email");
        if (update.empty()) {
            throw std::invalid_argument("update needs at least one of --name, --surname, --dept, --email");
        }

        openDatabase()->updateStudent(id, update);
        std::cout << "Student " << id << " updated.\n";
    } else if (cmd.name == "delete") {
        const int id = parseId(cmd.get("id"));
        openDatabase()->deleteStudent(id);
        std::cout << "Student " << id << " deleted.\n";
    }
    return kExitOk;
}

}  // namespace

int main(int argc, char* argv[]) {
    const std::vector<std::string> args(argv + 1, argv + argc);

    try {
        const sis::Command cmd = sis::parseArguments(args);
        if (cmd.name == "help") {
            std::cout << sis::usage();
            return kExitOk;
        }
        return run(cmd);
    } catch (const std::invalid_argument& e) {
        std::cerr << "Error: " << e.what() << "\n\n" << sis::usage();
        return kExitInvalidInput;
    } catch (const sis::StudentNotFound& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return kExitNotFound;
    } catch (const pqxx::unique_violation&) {
        std::cerr << "Error: a student with this ID or email already exists\n";
        return kExitDatabaseError;
    } catch (const pqxx::broken_connection& e) {
        std::cerr << "Error: cannot connect to the database: " << e.what() << '\n';
        return kExitDatabaseError;
    } catch (const pqxx::sql_error& e) {
        std::cerr << "Error: database error: " << e.what() << '\n';
        return kExitDatabaseError;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return kExitDatabaseError;
    }
}
