#include <regex>
#include <gtest/gtest.h>
#include "../include/log_parser.h"
#include "../include/query_engine.h"

class QueryEngineTest : public ::testing::Test {
protected:
    std::vector<LogEntry> entries;
    
    void SetUp() override {
        // create some test entries
        LogEntry e1;
        e1.parseTimestamp("2023-10-25T10:00:00");
        e1.level = LogLevel::INFO;
        e1.source = "AuthService";
        e1.message = "User logged in successfully";
        entries.push_back(e1);
        
        LogEntry e2;
        e2.parseTimestamp("2023-10-25T10:05:12");
        e2.level = LogLevel::ERROR;
        e2.source = "Database";
        e2.message = "Connection timeout";
        entries.push_back(e2);
        
        LogEntry e3;
        e3.parseTimestamp("2023-10-25T10:15:30");
        e3.level = LogLevel::WARN;
        e3.source = "AuthService";
        e3.message = "Multiple failed login attempts";
        entries.push_back(e3);
        
        LogEntry e4;
        e4.parseTimestamp("2023-10-25T10:20:00");
        e4.level = LogLevel::ERROR;
        e4.source = "Payment";
        e4.message = "Transaction rejected: insufficient funds";
        entries.push_back(e4);
        
        LogEntry e5;
        e5.parseTimestamp("2023-10-25T10:25:00");
        e5.level = LogLevel::INFO;
        e5.source = "Payment";
        e5.message = "Transaction 12345 processed";
        entries.push_back(e5);
    }
};

TEST_F(QueryEngineTest, FilterBySource) {
    QueryEngine engine(&entries);
    
    QueryFilter filter;
    filter.source = "AuthService";
    
    auto results = engine.query(filter);
    
    EXPECT_EQ(results.size(), 2);
    for(const auto& r : results) {
        EXPECT_EQ(r.source, "AuthService");
    }
}

TEST_F(QueryEngineTest, FilterByLevel) {
    QueryEngine engine(&entries);
    
    QueryFilter filter;
    filter.level = "ERROR";
    
    auto results = engine.query(filter);
    
    EXPECT_EQ(results.size(), 2);
    for(const auto& r : results) {
        EXPECT_EQ(r.level, LogLevel::ERROR);
    }
}

TEST_F(QueryEngineTest, FilterByMessage) {
    QueryEngine engine(&entries);
    
    QueryFilter filter;
    filter.message = "Transaction";
    
    auto results = engine.query(filter);
    
    EXPECT_EQ(results.size(), 2);
    for(const auto& r : results) {
        EXPECT_NE(r.message.find("Transaction"), std::string::npos);
    }
}

TEST_F(QueryEngineTest, FilterByTimeRange) {
    QueryEngine engine(&entries);
    
    QueryFilter filter;
    filter.timestamp_from = "2023-10-25T10:00:00";
    filter.timestamp_to = "2023-10-25T10:10:00";
    
    auto results = engine.query(filter);
    
    EXPECT_EQ(results.size(), 2);  // entries at 10:00 and 10:05
}

TEST_F(QueryEngineTest, CombinedFilter) {
    QueryEngine engine(&entries);
    
    QueryFilter filter;
    filter.level = "ERROR";
    filter.timestamp_from = "2023-10-25T10:00:00";
    filter.timestamp_to = "2023-10-25T10:10:00";
    
    auto results = engine.query(filter);
    
    EXPECT_EQ(results.size(), 1);  // only Database ERROR at 10:05
    EXPECT_EQ(results[0].source, "Database");
}

TEST_F(QueryEngineTest, NoMatches) {
    QueryEngine engine(&entries);
    
    QueryFilter filter;
    filter.source = "NonExistent";
    
    auto results = engine.query(filter);
    
    EXPECT_TRUE(results.empty());
}

TEST_F(QueryEngineTest, EmptyFilter) {
    QueryEngine engine(&entries);
    
    QueryFilter filter;  // no filters = return all
    
    auto results = engine.query(filter);
    
    EXPECT_EQ(results.size(), entries.size());
}

int main(int argc, char** argv) {
    testing::InitGoogleTest(&argc, argv);
    int final_result = RUN_ALL_TESTS();
    return final_result;
}