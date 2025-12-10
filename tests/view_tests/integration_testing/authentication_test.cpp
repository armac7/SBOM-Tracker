/*
 * Integration Test 1: Authentication Flow
 * Tests user login validation, role assignment, and password requirements
 */

#include <cassert>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "../src/model/Authentication.h"

void writeFile(const std::string& path, const std::string& content)
{
    std::ofstream out(path, std::ios::trunc);
    out << content;
    out.close();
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
    std::cout << "\n=== TEST 1: Authentication Flow Integration ===\n";
    
    resetTestEnvironment();
    setupTestUsers();

    // Test valid admin login
    Authentication auth1;
    bool result1 = auth1.authenticateUser("admin", "Admin123!");
    assert(result1 == true);
    assert(auth1.getRole() == 1);
    std::cout << "[PASS] Admin authentication successful\n";

    // Test valid user login
    Authentication auth2;
    bool result2 = auth2.authenticateUser("user1", "User123!");
    assert(result2 == true);
    assert(auth2.getRole() == 0);
    std::cout << "[PASS] User authentication successful\n";

    // Test invalid password
    Authentication auth3;
    bool result3 = auth3.authenticateUser("user1", "wrongpass");
    assert(result3 == false);
    std::cout << "[PASS] Invalid password rejected\n";

    // Test password validation (too short)
    Authentication auth4;
    bool result4 = auth4.authenticateUser("user1", "Short1!");
    assert(result4 == false);
    std::cout << "[PASS] Short password rejected\n";

    // Test password validation (missing symbol)
    Authentication auth5;
    bool result5 = auth5.authenticateUser("user1", "NoSymbol123");
    assert(result5 == false);
    std::cout << "[PASS] Password without symbol rejected\n";

    // Test password validation (missing uppercase)
    Authentication auth6;
    bool result6 = auth6.authenticateUser("user1", "lowercase123!");
    assert(result6 == false);
    std::cout << "[PASS] Password without uppercase rejected\n";

    // Test password validation (missing digit)
    Authentication auth7;
    bool result7 = auth7.authenticateUser("user1", "NoDigits!");
    assert(result7 == false);
    std::cout << "[PASS] Password without digit rejected\n";

    // Test non-existent user
    Authentication auth8;
    bool result8 = auth8.authenticateUser("nonexistent", "Password123!");
    assert(result8 == false);
    std::cout << "[PASS] Non-existent user rejected\n";

    std::cout << "\n[OK] Authentication Flow Integration - ALL TESTS PASSED\n\n";

    return 0;
}
