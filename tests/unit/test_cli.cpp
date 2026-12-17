// Unit tests for command-line parsing (no database needed)

#include <stdexcept>
#include <string>
#include <vector>

#include <gtest/gtest.h>

#include "Cli.h"

using sis::parseArguments;

TEST(CliTest, ParsesAddWithAllOptions) {
    const auto cmd = parseArguments({"add", "--id", "1001", "--name", "Ali", "--surname", "Yilmaz",
                                     "--dept", "CSE", "--email", "ali@school.edu"});
    EXPECT_EQ(cmd.name, "add");
    EXPECT_EQ(cmd.get("id"), "1001");
    EXPECT_EQ(cmd.get("name"), "Ali");
    EXPECT_EQ(cmd.get("dept"), "CSE");
    EXPECT_EQ(cmd.options.size(), 5u);
}

TEST(CliTest, HelpAliasesAreRecognized) {
    EXPECT_EQ(parseArguments({"--help"}).name, "help");
    EXPECT_EQ(parseArguments({"-h"}).name, "help");
}

TEST(CliTest, RejectsMissingAndUnknownCommands) {
    EXPECT_THROW(parseArguments({}), std::invalid_argument);
    EXPECT_THROW(parseArguments({"foo"}), std::invalid_argument);
}

TEST(CliTest, RejectsUnknownOption) {
    EXPECT_THROW(parseArguments({"add", "--age", "20"}), std::invalid_argument);
}

TEST(CliTest, RejectsOptionWithoutValue) {
    EXPECT_THROW(parseArguments({"delete", "--id"}), std::invalid_argument);
}

TEST(CliTest, RejectsAnotherOptionInPlaceOfAValue) {
    EXPECT_THROW(parseArguments({"update", "--id", "1002", "--name", "--surname"}),
                 std::invalid_argument);
    EXPECT_THROW(parseArguments({"add", "--name", "--unknown"}), std::invalid_argument);
}

TEST(CliTest, RejectsOptionsUnusedByTheCommand) {
    EXPECT_THROW(parseArguments({"list", "--id", "1002"}), std::invalid_argument);
    EXPECT_THROW(parseArguments({"help", "--name", "Ali"}), std::invalid_argument);
    EXPECT_THROW(parseArguments({"delete", "--id", "1002", "--email", "a@b.org"}),
                 std::invalid_argument);
}

TEST(CliTest, PreservesSpacesHyphensAndUtf8InValues) {
    const auto cmd = parseArguments({"update", "--id", "1002", "--name", "Ömer-Ali",
                                     "--dept", "Computer Engineering"});
    EXPECT_EQ(cmd.get("name"), "Ömer-Ali");
    EXPECT_EQ(cmd.get("dept"), "Computer Engineering");
}

TEST(CliTest, RejectsDuplicateOption) {
    EXPECT_THROW(parseArguments({"delete", "--id", "1", "--id", "2"}), std::invalid_argument);
}

TEST(CliTest, GetThrowsForMissingRequiredOption) {
    const auto cmd = parseArguments({"delete"});
    EXPECT_FALSE(cmd.has("id"));
    EXPECT_THROW(cmd.get("id"), std::invalid_argument);
}
