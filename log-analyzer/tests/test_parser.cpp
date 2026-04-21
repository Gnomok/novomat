#include <regex>
#include <gtest/gtest.h>
#include "../include/log_parser.h"

TEST(ParserTest, ParseValidLine) {
    std::string line = "[2023-10-25T10:00:00] [INFO] [AuthService] User logged in successfully";
    
    LogEntry entry;
    bool success = LogParser::parseLogLine(line, entry);
    
    EXPECT_TRUE(success);
    EXPECT_EQ(entry.timestamp_str, "2023-10-25T10:00:00");
    EXPECT_EQ(entry.level, LogLevel::INFO);
    EXPECT_EQ(entry.source, "AuthService");
    EXPECT_EQ(entry.message, "User logged in successfully");
}

TEST(ParserTest, ParseError) {
    std::string line = "[2023-10-25T10:05:12] [ERROR] [Database] Connection timeout";
    
    LogEntry entry;
    bool success = LogParser::parseLogLine(line, entry);
    
    EXPECT_TRUE(success);
    EXPECT_EQ(entry.level, LogLevel::ERROR);
    EXPECT_EQ(entry.source, "Database");
    EXPECT_EQ(entry.message, "Connection timeout");
}

TEST(ParserTest, ParseWarning) {
    std::string line = "[2023-10-25T10:15:30] [WARN] [AuthService] Multiple failed login attempts";
    
    LogEntry entry;
    bool success = LogParser::parseLogLine(line, entry);
    
    EXPECT_TRUE(success);
    EXPECT_EQ(entry.level, LogLevel::WARN);
}

TEST(ParserTest, InvalidFormat) {
    std::string line = "This is not a valid log line";
    
    LogEntry entry;
    bool success = LogParser::parseLogLine(line, entry);
    
    EXPECT_FALSE(success);
}

TEST(ParserTest, EmptyLine) {
    std::string line = "";
    
    LogEntry entry;
    bool success = LogParser::parseLogLine(line, entry);
    
    EXPECT_FALSE(success);
}

TEST(ParserTest, MessageWithSpecialChars) {
    std::string line = "[2023-10-25T10:20:00] [ERROR] [Payment] Transaction rejected: insufficient funds";
    
    LogEntry entry;
    bool success = LogParser::parseLogLine(line, entry);
    
    EXPECT_TRUE(success);
    EXPECT_EQ(entry.message, "Transaction rejected: insufficient funds");
}

int main(int argc, char** argv) {
    testing::InitGoogleTest(&argc, argv);
    int final_result = RUN_ALL_TESTS();
    return final_result;
}