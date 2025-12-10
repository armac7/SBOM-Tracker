/*
 * Integration Test 6: Logging Integration
 * Tests that admin actions are properly logged
 */

#include <cassert>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "model/admin.h"
#include "model/log.h"

void writeFile(const std::string& path, const std::string& content)
{
    std::ofstream out(path, std::ios::trunc);
    out << content;
    out.close();
}

std::string readFile(const std::string& path)
{
    std::ifstream in(path);
    std::stringstream buffer;
    buffer << in.rdbuf();
    return buffer.str();
}

void resetTestEnvironment()
{
    writeFile("users.txt", "");
    writeFile("projects.txt", "");
    writeFile("sboms.txt", "");
    writeFile("logs.txt", "");
}

void setupTestUsers()
{
    writeFile("users.txt",
              "admin,Admin123!,1,Admin User,admin@test.com\n"
              "user1,User123!,0,Regular User,user1@test.com\n"
              "user2,User456!,0,Another User,user2@test.com\n");
}

int main()
{
    std::cout << "\n=== TEST 4: Logging Integration ===\n";
    
    resetTestEnvironment();
    setupTestUsers();

    Admin admin("admin", "Admin User", "admin@test.com");
    
    // Create user - should log
    admin.createUser("testuser", "TestUser123!", false, "Test", "test@test.com");
    std::cout << "[PASS] User created\n";
    
    std::string logContent = readFile("logs.txt");
    assert(!logContent.empty());
    assert(logContent.find("admin") != std::string::npos);
    assert(logContent.find("Create") != std::string::npos);
    assert(logContent.find("testuser") != std::string::npos);
    std::cout << "[PASS] User creation logged\n";

    // Verify log ID starts at 001
    assert(logContent.find("001") != std::string::npos);
    std::cout << "[PASS] First log has ID 001\n";

    // Delete user - should log
    admin.deleteUser("testuser");
    std::cout << "[PASS] User deleted\n";
    
    logContent = readFile("logs.txt");
    assert(logContent.find("Delete") != std::string::npos);
    assert(logContent.find("002") != std::string::npos);
    std::cout << "[PASS] User deletion logged with ID 002\n";

    // Verify log has multiple entries
    std::ifstream logFile("logs.txt");
    int lineCount = 0;
    std::string line;
    while (std::getline(logFile, line)) {
        if (!line.empty()) lineCount++;
    }
    assert(lineCount == 2);
    std::cout << "[PASS] Multiple log entries present\n";

    // Test log format (CSV with 5 fields)
    logFile.clear();
    logFile.seekg(0);
    std::getline(logFile, line);
    int commaCount = 0;
    for (char c : line) {
        if (c == ',') commaCount++;
    }
    assert(commaCount == 4);
    std::cout << "[PASS] Log format correct (5 CSV fields)\n";

    // Create multiple users to test log ID increment
    admin.createUser("user3", "User123!", false, "User Three", "u3@test.com");
    admin.createUser("user4", "User123!", false, "User Four", "u4@test.com");
    
    logContent = readFile("logs.txt");
    assert(logContent.find("003") != std::string::npos);
    assert(logContent.find("004") != std::string::npos);
    std::cout << "[PASS] Log IDs increment correctly\n";

    // Verify timestamp is present
    assert(logContent.find(":") != std::string::npos);
    std::cout << "[PASS] Timestamps present in logs\n";

    // Test direct log creation
    eventLog customLog("admin", "TestAction", "TestEntry");
    int result = customLog.recordLogs();
    assert(result == 1);
    std::cout << "[PASS] Direct log creation successful\n";

    logContent = readFile("logs.txt");
    assert(logContent.find("TestAction") != std::string::npos);
    assert(logContent.find("TestEntry") != std::string::npos);
    std::cout << "[PASS] Custom log entry recorded\n";

    std::cout << "\n[OK] Logging Integration - ALL TESTS PASSED\n\n";

    return 0;
}
