// Unit tests for input validation (no database needed)

#include <stdexcept>
#include <string>

#include <gtest/gtest.h>

#include "Student.h"
#include "Validator.h"

TEST(ValidatorTest, ParsesValidIds) {
    EXPECT_EQ(sis::parseId("1"), 1);
    EXPECT_EQ(sis::parseId("1001"), 1001);
    EXPECT_EQ(sis::parseId("999999999"), 999999999);
}

TEST(ValidatorTest, RejectsInvalidIds) {
    EXPECT_THROW(sis::parseId("0"), std::invalid_argument);
    EXPECT_THROW(sis::parseId("-5"), std::invalid_argument);
    EXPECT_THROW(sis::parseId("abc"), std::invalid_argument);
    EXPECT_THROW(sis::parseId("12a"), std::invalid_argument);
    EXPECT_THROW(sis::parseId(""), std::invalid_argument);
    EXPECT_THROW(sis::parseId("1234567890"), std::invalid_argument);  // 10 digits
}

TEST(ValidatorTest, RejectsEmptyOrBlankText) {
    EXPECT_THROW(sis::validateText("name", ""), std::invalid_argument);
    EXPECT_THROW(sis::validateText("name", "   "), std::invalid_argument);
    EXPECT_NO_THROW(sis::validateText("name", "Ali"));
}

TEST(ValidatorTest, CountsUtf8CharactersForLengthLimit) {
    std::string fifty;
    for (int i = 0; i < 50; ++i) fifty += "ü";  // 50 characters, 100 bytes
    EXPECT_NO_THROW(sis::validateText("name", fifty));
    EXPECT_THROW(sis::validateText("name", fifty + "a"), std::invalid_argument);
}

TEST(ValidatorTest, AcceptsValidEmails) {
    EXPECT_NO_THROW(sis::validateEmail("ali@school.edu"));
    EXPECT_NO_THROW(sis::validateEmail("ali.yilmaz+test@stu.fbu.edu.tr"));
}

TEST(ValidatorTest, RejectsInvalidEmails) {
    EXPECT_THROW(sis::validateEmail("bad-email"), std::invalid_argument);
    EXPECT_THROW(sis::validateEmail("x@y"), std::invalid_argument);
    EXPECT_THROW(sis::validateEmail("@school.edu"), std::invalid_argument);
    EXPECT_THROW(sis::validateEmail("ali@@school.edu"), std::invalid_argument);
}

TEST(ValidatorTest, UpdateNeedsAtLeastOneField) {
    sis::StudentUpdate update;
    EXPECT_THROW(sis::validateUpdate(update), std::invalid_argument);
    update.email = "new@school.edu";
    EXPECT_NO_THROW(sis::validateUpdate(update));
}
