#pragma once

#include <stdexcept>
#include <string>
#include <vector>

#include <pqxx/pqxx>

#include "Student.h"

namespace sis {

// Connection settings, read from the DB_* environment variables
struct DbConfig {
    std::string host = "sis-db";
    std::string port = "5432";
    std::string name = "sis_db";
    std::string user = "sis_user";
    std::string password;

    static DbConfig fromEnvironment();
    std::string connectionString() const;
};

// Thrown when no student with the given ID exists
class StudentNotFound : public std::runtime_error {
public:
    explicit StudentNotFound(int id);
};

// All database access goes through this class.
// Every write runs in its own transaction: it is committed only when every
// statement succeeds, otherwise it is rolled back automatically.
class Database {
public:
    // Opens the connection; throws pqxx::broken_connection on failure
    explicit Database(const DbConfig& config);

    // Creates the students table if it does not exist yet
    void ensureSchema();

    void addStudent(const Student& student);
    std::vector<Student> listStudents();
    void updateStudent(int id, const StudentUpdate& update);  // throws StudentNotFound
    void deleteStudent(int id);                                // throws StudentNotFound

private:
    pqxx::connection conn_;
};

}  // namespace sis
