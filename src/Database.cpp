#include "Database.h"

#include <cstdlib>
#include <optional>
#include <utility>

namespace sis {

namespace {

std::string envOr(const char* key, const std::string& fallback) {
    const char* value = std::getenv(key);
    return (value != nullptr && *value != '\0') ? std::string(value) : fallback;
}

}  // namespace

DbConfig DbConfig::fromEnvironment() {
    DbConfig config;
    config.host = envOr("DB_HOST", config.host);
    config.port = envOr("DB_PORT", config.port);
    config.name = envOr("DB_NAME", config.name);
    config.user = envOr("DB_USER", config.user);
    config.password = envOr("DB_PASSWORD", config.password);
    return config;
}

std::string DbConfig::connectionString() const {
    return "host=" + host + " port=" + port + " dbname=" + name + " user=" + user +
           " password=" + password + " connect_timeout=5";
}

StudentNotFound::StudentNotFound(int id)
    : std::runtime_error("student with ID " + std::to_string(id) + " not found") {}

Database::Database(const DbConfig& config) : conn_(config.connectionString()) {}

void Database::ensureSchema() {
    pqxx::work txn(conn_);
    txn.exec(
        "CREATE TABLE IF NOT EXISTS students ("
        "  id         INTEGER      PRIMARY KEY CHECK (id > 0),"
        "  name       VARCHAR(50)  NOT NULL,"
        "  surname    VARCHAR(50)  NOT NULL,"
        "  department VARCHAR(50)  NOT NULL,"
        "  email      VARCHAR(100) NOT NULL UNIQUE,"
        "  created_at TIMESTAMP    NOT NULL DEFAULT CURRENT_TIMESTAMP"
        ")");
    txn.commit();
}

void Database::addStudent(const Student& student) {
    pqxx::work txn(conn_);
    // Parameterized query: values are sent separately from the SQL text,
    // so user input can never change the statement (no SQL injection)
    txn.exec_params(
        "INSERT INTO students (id, name, surname, department, email) "
        "VALUES ($1, $2, $3, $4, $5)",
        student.id, student.name, student.surname, student.department, student.email);
    txn.commit();
}

std::vector<Student> Database::listStudents() {
    pqxx::read_transaction txn(conn_);
    const pqxx::result rows =
        txn.exec("SELECT id, name, surname, department, email FROM students ORDER BY id");

    std::vector<Student> students;
    students.reserve(rows.size());
    for (const auto& row : rows) {
        Student student;
        student.id = row[0].as<int>();
        student.name = row[1].as<std::string>();
        student.surname = row[2].as<std::string>();
        student.department = row[3].as<std::string>();
        student.email = row[4].as<std::string>();
        students.push_back(std::move(student));
    }
    return students;
}

void Database::updateStudent(int id, const StudentUpdate& update) {
    pqxx::work txn(conn_);

    // Lock the row so nobody else changes it while we update it
    const pqxx::result existing =
        txn.exec_params("SELECT 1 FROM students WHERE id = $1 FOR UPDATE", id);
    if (existing.empty()) {
        throw StudentNotFound(id);  // txn is rolled back when it goes out of scope
    }

    // Column names come from this fixed list, never from user input
    const std::pair<const char*, const std::optional<std::string>*> fields[] = {
        {"name", &update.name},
        {"surname", &update.surname},
        {"department", &update.department},
        {"email", &update.email},
    };
    for (const auto& [column, value] : fields) {
        if (value->has_value()) {
            txn.exec_params(std::string("UPDATE students SET ") + column + " = $1 WHERE id = $2",
                            value->value(), id);
        }
    }

    // All changes become visible together, or none of them if anything failed above
    txn.commit();
}

void Database::deleteStudent(int id) {
    pqxx::work txn(conn_);
    const pqxx::result result = txn.exec_params("DELETE FROM students WHERE id = $1", id);
    if (result.affected_rows() == 0) {
        throw StudentNotFound(id);
    }
    txn.commit();
}

}  // namespace sis
