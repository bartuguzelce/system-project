// Integration tests against a real PostgreSQL server.
//
// They use a separate database (sis_test) on the same server, so the real
// data in sis_db is never touched. Connection settings come from the DB_*
// environment variables, exactly like the application.

#include <memory>
#include <string>
#include <vector>

#include <gtest/gtest.h>
#include <pqxx/pqxx>

#include "Database.h"
#include "Student.h"

namespace {

const char* kTestDatabase = "sis_test";

sis::DbConfig testConfig() {
    sis::DbConfig config = sis::DbConfig::fromEnvironment();
    config.name = kTestDatabase;
    return config;
}

// Creates the test database once (CREATE DATABASE cannot run inside a transaction)
void createTestDatabaseIfMissing() {
    pqxx::connection admin(sis::DbConfig::fromEnvironment().connectionString());
    pqxx::nontransaction txn(admin);
    const pqxx::result exists =
        txn.exec_params("SELECT 1 FROM pg_database WHERE datname = $1", kTestDatabase);
    if (exists.empty()) {
        txn.exec(std::string("CREATE DATABASE ") + kTestDatabase);
    }
}

sis::Student makeStudent(int id, const std::string& name, const std::string& email) {
    sis::Student s;
    s.id = id;
    s.name = name;
    s.surname = "Test";
    s.department = "CSE";
    s.email = email;
    return s;
}

}  // namespace

// Every test starts with an empty students table
class DatabaseTest : public ::testing::Test {
protected:
    static void SetUpTestSuite() { createTestDatabaseIfMissing(); }

    void SetUp() override {
        db_ = std::make_unique<sis::Database>(testConfig());
        db_->ensureSchema();
        pqxx::connection conn(testConfig().connectionString());
        pqxx::work txn(conn);
        txn.exec("TRUNCATE students");
        txn.commit();
    }

    std::unique_ptr<sis::Database> db_;
};

TEST_F(DatabaseTest, AddedStudentAppearsInList) {
    db_->addStudent(makeStudent(1001, "Ali", "ali@school.edu"));
    db_->addStudent(makeStudent(1002, "Ayse", "ayse@school.edu"));

    const auto students = db_->listStudents();
    ASSERT_EQ(students.size(), 2u);
    EXPECT_EQ(students[0].id, 1001);  // ordered by ID
    EXPECT_EQ(students[0].name, "Ali");
    EXPECT_EQ(students[1].email, "ayse@school.edu");
}

TEST_F(DatabaseTest, DuplicateIdIsRejected) {
    db_->addStudent(makeStudent(1001, "Ali", "ali@school.edu"));
    EXPECT_THROW(db_->addStudent(makeStudent(1001, "Veli", "veli@school.edu")), pqxx::unique_violation);
    EXPECT_EQ(db_->listStudents().size(), 1u);
}

TEST_F(DatabaseTest, DuplicateEmailIsRejected) {
    db_->addStudent(makeStudent(1001, "Ali", "ali@school.edu"));
    EXPECT_THROW(db_->addStudent(makeStudent(1002, "Veli", "ali@school.edu")), pqxx::unique_violation);
}

TEST_F(DatabaseTest, UpdateChangesOnlyGivenFields) {
    db_->addStudent(makeStudent(1001, "Ali", "ali@school.edu"));

    sis::StudentUpdate update;
    update.email = "ali.yilmaz@school.edu";
    db_->updateStudent(1001, update);

    const auto students = db_->listStudents();
    ASSERT_EQ(students.size(), 1u);
    EXPECT_EQ(students[0].email, "ali.yilmaz@school.edu");
    EXPECT_EQ(students[0].name, "Ali");  // unchanged
}

TEST_F(DatabaseTest, FailedUpdateIsRolledBack) {
    db_->addStudent(makeStudent(1001, "Ali", "ali@school.edu"));
    db_->addStudent(makeStudent(1002, "Ayse", "ayse@school.edu"));

    // The name change succeeds first, then the email conflicts -> whole transaction rolls back
    sis::StudentUpdate update;
    update.name = "Veli";
    update.email = "ayse@school.edu";
    EXPECT_THROW(db_->updateStudent(1001, update), pqxx::unique_violation);

    const auto students = db_->listStudents();
    EXPECT_EQ(students[0].name, "Ali");
    EXPECT_EQ(students[0].email, "ali@school.edu");
}

TEST_F(DatabaseTest, UpdateOfMissingStudentThrowsNotFound) {
    sis::StudentUpdate update;
    update.name = "Nobody";
    EXPECT_THROW(db_->updateStudent(9999, update), sis::StudentNotFound);
}

TEST_F(DatabaseTest, DeleteRemovesStudent) {
    db_->addStudent(makeStudent(1001, "Ali", "ali@school.edu"));
    db_->deleteStudent(1001);
    EXPECT_TRUE(db_->listStudents().empty());
}

TEST_F(DatabaseTest, DeleteOfMissingStudentThrowsNotFound) {
    EXPECT_THROW(db_->deleteStudent(9999), sis::StudentNotFound);
}
