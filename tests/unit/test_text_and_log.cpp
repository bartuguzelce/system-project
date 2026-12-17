// Unit tests for text helpers and log line formatting (no database needed)

#include <string>

#include <gtest/gtest.h>

#include "Logger.h"
#include "TextUtils.h"

TEST(TextUtilsTest, CountsUtf8Characters) {
    EXPECT_EQ(sis::utf8Length("Ali"), 3u);
    EXPECT_EQ(sis::utf8Length("Ömer"), 4u);       // 5 bytes
    EXPECT_EQ(sis::utf8Length("Güzelce"), 7u);    // 8 bytes
}

TEST(TextUtilsTest, PadsByCharactersNotBytes) {
    EXPECT_EQ(sis::padRight("Ali", 6), "Ali   ");
    EXPECT_EQ(sis::padRight("Ömer", 6), "Ömer  ");
    EXPECT_EQ(sis::utf8Length(sis::padRight("Güzelce", 16)), 16u);
}

TEST(LoggerTest, FormatsLogLine) {
    EXPECT_EQ(sis::formatLogLine(sis::LogLevel::Info, "add id=1001 OK", "2026-12-17 10:00:00"),
              "2026-12-17 10:00:00 [INFO] add id=1001 OK");
    EXPECT_EQ(sis::formatLogLine(sis::LogLevel::Error, "delete id=5 FAILED", "2026-12-17 10:00:01"),
              "2026-12-17 10:00:01 [ERROR] delete id=5 FAILED");
}

TEST(LoggerTest, TimestampHasExpectedFormat) {
    const std::string ts = sis::currentTimestamp();
    ASSERT_EQ(ts.size(), 19u);  // YYYY-MM-DD HH:MM:SS
    EXPECT_EQ(ts[4], '-');
    EXPECT_EQ(ts[10], ' ');
    EXPECT_EQ(ts[13], ':');
}
