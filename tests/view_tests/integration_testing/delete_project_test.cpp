/*
 * Integration Test 7: Project Delete Test
 * Tests that deleting a project also deletes its SBOMs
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
    std::cout << "\n=== TEST 5: Project Delete Cascade Integration ===\n";
    
    resetTestEnvironment();
    setupTestUsers();

    User user("user1", false, "Regular User", "user1@test.com");
    
    // Create project with SBOMs
    user.createProject("P1", "Test Project", "Description");
    std::cout << "[PASS] Project created\n";
    
    user.addSBOM("P1", "S1", "React", "18.0.0", "MIT", "npm", "Library");
    user.addSBOM("P1", "S2", "Vue", "3.0.0", "MIT", "npm", "Framework");
    user.addSBOM("P1", "S3", "Angular", "15.0.0", "MIT", "npm", "Framework");
    std::cout << "[PASS] 3 SBOMs added to project\n";
    
    // Verify SBOMs exist
    std::string sbomContent = readFile("sboms.txt");
    assert(sbomContent.find("S1") != std::string::npos);
    assert(sbomContent.find("S2") != std::string::npos);
    assert(sbomContent.find("S3") != std::string::npos);
    assert(sbomContent.find("React") != std::string::npos);
    assert(sbomContent.find("Vue") != std::string::npos);
    assert(sbomContent.find("Angular") != std::string::npos);
    std::cout << "[PASS] SBOMs exist in database\n";

    // Create another project to ensure selective deletion
    user.createProject("P2", "Keep Project", "Should not be deleted");
    user.addSBOM("P2", "S4", "Express", "4.0.0", "MIT", "npm", "Backend");
    std::cout << "[PASS] Second project created with SBOM\n";

    // Delete first project (simulating ProjectDashboardView delete action)
    bool deleteResult = user.deleteProject("P1");
    assert(deleteResult == true);
    std::cout << "[PASS] Project P1 deleted\n";

    // Verify project's SBOMs are deleted
    sbomContent = readFile("sboms.txt");
    assert(sbomContent.find("S1") == std::string::npos);
    assert(sbomContent.find("S2") == std::string::npos);
    assert(sbomContent.find("S3") == std::string::npos);
    std::cout << "[PASS] Project P1 SBOMs cascade deleted\n";

    // Verify second project's SBOM still exists
    assert(sbomContent.find("S4") != std::string::npos);
    assert(sbomContent.find("Express") != std::string::npos);
    std::cout << "[PASS] Project P2 SBOM not affected\n";

    // Verify project removed from projects.txt
    std::string projectContent = readFile("projects.txt");
    assert(projectContent.find("P1") == std::string::npos);
    assert(projectContent.find("Test Project") == std::string::npos);
    std::cout << "[PASS] Project P1 removed from database\n";

    // Verify second project still in database
    assert(projectContent.find("P2") != std::string::npos);
    assert(projectContent.find("Keep Project") != std::string::npos);
    std::cout << "[PASS] Project P2 still in database\n";

    // Reload user and verify project count
    User reloadUser("user1", false, "Regular User", "user1@test.com");
    assert(reloadUser.getProjectCount() == 1);
    assert(reloadUser.getProject("P1") == nullptr);
    assert(reloadUser.getProject("P2") != nullptr);
    std::cout << "[PASS] User sees only remaining project\n";

    // Test deleting non-existent project
    bool deleteNonExistent = user.deleteProject("P999");
    assert(deleteNonExistent == false);
    std::cout << "[PASS] Cannot delete non-existent project\n";

    // Delete remaining project
    user.deleteProject("P2");
    assert(reloadUser.getProjectCount() == 1); // Still cached
    
    User finalReload("user1", false, "Regular User", "user1@test.com");
    assert(finalReload.getProjectCount() == 0);
    std::cout << "[PASS] All projects deleted\n";

    // Verify all SBOMs gone
    sbomContent = readFile("sboms.txt");
    assert(sbomContent.empty() || sbomContent.find("S4") == std::string::npos);
    std::cout << "[PASS] All SBOMs deleted\n";

    std::cout << "\n[OK] Project Delete Cascade Integration - ALL TESTS PASSED\n\n";

    return 0;
}
