/*
 * This gtest file will test the log component
 */

#include <cstdio>
#include <fstream>
#include <gtest/gtest.h>
#include <string>

#include "log.h"

class LogTest : public ::testing::Test
{
  protected:
    void SetUp() override
    {
        std::ofstream ofile("model/logs.txt");
        ofile.close();
    }

    void TearDown() override { std::remove("model/logs.txt"); }

    int countLines(const std::string& fn)
    {
        std::ifstream file(fn);
        int count = 0;
        std::string line;
        while (std::getline(file, line)) {
            count++;
        }
        return count;
    }
};

TEST_F(LogTest, RecordLogCreatesEntry)
{
    eventLog myLog("user123", "CREATE_PROJECT", "Project_Alpha");
    myLog.recordLogs();

    std::ifstream file("model/logs.txt");
    ASSERT_TRUE(file.is_open());

    std::string line;
    std::getline(file, line);

    EXPECT_NE(line.find("001"), std::string::npos);
    EXPECT_NE(line.find("user123"), std::string::npos);
    EXPECT_NE(line.find("CREATE_PROJECT"), std::string::npos);
    EXPECT_NE(line.find("Project_Alpha"), std::string::npos);
}
TEST_F(LogTest, RecordLogs_IncrementsID)
{
    eventLog log1("user1", "Create", "Item1");
    log1.recordLogs();

    eventLog log2("user1", "Edit", "Item2");
    log2.recordLogs();

    std::ifstream file("model/logs.txt");
    std::string line1, line2;
    std::getline(file, line1);
    std::getline(file, line2);

    // Check that ID incremented from 001 to 002
    EXPECT_NE(line1.find("001"), std::string::npos);
    EXPECT_NE(line2.find("002"), std::string::npos);
}

TEST_F(LogTest, GetLogs_AccessDenied_For_NonAdmin)
{
    eventLog log("user1", "Create", "Item1");
    log.recordLogs();

    testing::internal::CaptureStdout();

    log.getLogs("0");

    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_NE(output.find("access denied"), std::string::npos);
}

TEST_F(LogTest, GetLogs_AccessGranted_For_Admin)
{
    eventLog log("user1", "Create", "Item1");
    log.recordLogs();

    testing::internal::CaptureStdout();

    log.getLogs("1");

    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_NE(output.find("access granted"), std::string::npos);
    EXPECT_NE(output.find("Item1"), std::string::npos);
}
