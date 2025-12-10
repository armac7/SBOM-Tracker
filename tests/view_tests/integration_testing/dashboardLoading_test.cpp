/*
 * Integration Test 2: Project Dashboard Data Loading
 * Tests multi-user project loading and data isolation
 */

#include <cassert>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "model/user.h"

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
    std::cout << "\n=== TEST 2: Project Dashboard Data Loading ===\n";
    
    resetTestEnvironment();
    setupTestUsers();

    // Create projects for different users
    User user1("user1", false, "Regular User", "user1@test.com");
    user1.createProject("P1", "Project One", "Description 1");
    user1.createProject("P2", "Project Two", "Description 2");
    std::cout << "[PASS] User1 created 2 projects\n";

    User user2("user2", false, "Another User", "user2@test.com");
    user2.createProject("P3", "Project Three", "Description 3");
    std::cout << "[PASS] User2 created 1 project\n";

    // Verify user1 sees only their projects
    User reloadUser1("user1", false, "Regular User", "user1@test.com");
    assert(reloadUser1.getProjectCount() == 2);
    std::cout << "[PASS] User1 sees 2 projects\n";

    // Verify user2 sees only their projects
    User reloadUser2("user2", false, "Another User", "user2@test.com");
    assert(reloadUser2.getProjectCount() == 1);
    std::cout << "[PASS] User2 sees 1 project\n";

    // Verify projects.txt contains all projects
    std::string projectsContent = readFile("projects.txt");
    assert(projectsContent.find("P1") != std::string::npos);
    assert(projectsContent.find("P2") != std::string::npos);
    assert(projectsContent.find("P3") != std::string::npos);
    std::cout << "[PASS] All projects in database\n";

    // Verify project details
    Project* p1 = reloadUser1.getProject("P1");
    assert(p1 != nullptr);
    assert(p1->projectName == "Project One");
    assert(p1->description == "Description 1");
    std::cout << "[PASS] Project details loaded correctly\n";

    // Test that user1 cannot access user2's projects
    Project* p3 = reloadUser1.getProject("P3");
    assert(p3 == nullptr);
    std::cout << "[PASS] User1 cannot access User2's projects\n";

    std::cout << "\n[OK] Project Dashboard Data Loading - ALL TESTS PASSED\n\n";

    return 0;
}
