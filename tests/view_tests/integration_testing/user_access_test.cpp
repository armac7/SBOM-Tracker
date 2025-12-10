/*
 * Integration Test 8: Multi-User Isolation
 * Tests that users can only access their own projects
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
    std::cout << "\n=== TEST 6: Multi-User Isolation ===\n";
    
    resetTestEnvironment();
    setupTestUsers();

    // User1 creates projects
    User user1("user1", false, "User One", "user1@test.com");
    user1.createProject("P1", "User1 Project 1", "Desc1");
    user1.createProject("P2", "User1 Project 2", "Desc2");
    user1.addSBOM("P1", "S1", "React", "18.0.0", "MIT", "npm", "Lib");
    std::cout << "[PASS] User1 created 2 projects with 1 SBOM\n";

    // User2 creates projects
    User user2("user2", false, "User Two", "user2@test.com");
    user2.createProject("P3", "User2 Project 1", "Desc3");
    user2.addSBOM("P3", "S2", "Vue", "3.0.0", "MIT", "npm", "Lib");
    std::cout << "[PASS] User2 created 1 project with 1 SBOM\n";

    // Verify user1 only sees their projects
    User checkUser1("user1", false, "User One", "user1@test.com");
    assert(checkUser1.getProjectCount() == 2);
    assert(checkUser1.getProject("P1") != nullptr);
    assert(checkUser1.getProject("P2") != nullptr);
    assert(checkUser1.getProject("P3") == nullptr);
    std::cout << "[PASS] User1 sees only their 2 projects\n";

    // Verify user2 only sees their projects
    User checkUser2("user2", false, "User Two", "user2@test.com");
    assert(checkUser2.getProjectCount() == 1);
    assert(checkUser2.getProject("P3") != nullptr);
    assert(checkUser2.getProject("P1") == nullptr);
    assert(checkUser2.getProject("P2") == nullptr);
    std::cout << "[PASS] User2 sees only their 1 project\n";

    // Verify user1 can access their SBOM
    Project* p1 = checkUser1.getProject("P1");
    assert(p1->SBOMList.size() == 1);
    assert(p1->SBOMList[0].sbomID == "S1");
    std::cout << "[PASS] User1 can access their SBOM\n";

    // Verify user2 can access their SBOM
    Project* p3 = checkUser2.getProject("P3");
    assert(p3->SBOMList.size() == 1);
    assert(p3->SBOMList[0].sbomID == "S2");
    std::cout << "[PASS] User2 can access their SBOM\n";

    // Test user2 cannot modify user1's SBOM
    bool editResult = user2.editSBOM("P1", "S1", "Hacked", "1.0", 
                                     "MIT", "npm", "Should fail");
    assert(editResult == false);
    std::cout << "[PASS] User2 cannot edit User1's SBOM\n";

    // Test user2 cannot delete user1's SBOM
    bool deleteResult = user2.deleteSBOM("P1", "S1");
    assert(deleteResult == false);
    std::cout << "[PASS] User2 cannot delete User1's SBOM\n";

    // Test user2 cannot add SBOM to user1's project
    bool addResult = user2.addSBOM("P1", "S3", "Malicious", "1.0", 
                                   "MIT", "npm", "Should fail");
    assert(addResult == false);
    std::cout << "[PASS] User2 cannot add SBOM to User1's project\n";

    // Verify user1's SBOM unchanged
    User verifyUser1("user1", false, "User One", "user1@test.com");
    Project* verifyP1 = verifyUser1.getProject("P1");
    assert(verifyP1->SBOMList.size() == 1);
    assert(verifyP1->SBOMList[0].componentName == "React");
    std::cout << "[PASS] User1's SBOM remains unchanged\n";

    // Test user1 modifying their own project works
    bool user1Edit = user1.editSBOM("P1", "S1", "React", "18.2.0", 
                                    "MIT", "npm", "Updated");
    assert(user1Edit == true);
    std::cout << "[PASS] User1 can edit their own SBOM\n";

    // Create third user and verify isolation
    User user3("user2", false, "User Two Again", "user2@test.com");
    user3.createProject("P4", "Another Project", "Desc4");
    
    User checkUser3("user2", false, "User Two Again", "user2@test.com");
    assert(checkUser3.getProjectCount() == 2);
    assert(checkUser3.getProject("P3") != nullptr);
    assert(checkUser3.getProject("P4") != nullptr);
    std::cout << "[PASS] User2 can create multiple projects\n";

    // Verify user1 still isolated
    User finalCheck1("user1", false, "User One", "user1@test.com");
    assert(finalCheck1.getProjectCount() == 2);
    assert(finalCheck1.getProject("P4") == nullptr);
    std::cout << "[PASS] User1 still isolated from User2's new project\n";

    std::cout << "\n[OK] Multi-User Isolation - ALL TESTS PASSED\n\n";

    return 0;
}
