/*
 * Integration Test 4: Add/Edit SBOM View
 * Tests creating and modifying SBOM entries through view actions
 */

#include <cassert>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "model/user.h"
#include "model/project.h"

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
    std::cout << "\n=== TEST 3: Add/Edit SBOM View Integration ===\n";
    
    resetTestEnvironment();
    setupTestUsers();

    User user("user1", false, "Regular User", "user1@test.com");
    user.createProject("P1", "Test Project", "Test Description");
    std::cout << "[PASS] Project created\n";

    // Add SBOM (simulating AddSBOMView save action)
    bool addResult = user.addSBOM("P1", "S1", "Express", "4.18.0", 
                                  "MIT", "npm", "Web framework");
    assert(addResult == true);
    std::cout << "[PASS] SBOM added via view action\n";

    // Verify SBOM was added
    User verifyAdd("user1", false, "Regular User", "user1@test.com");
    Project* proj = verifyAdd.getProject("P1");
    assert(proj->SBOMList.size() == 1);
    assert(proj->SBOMList[0].componentName == "Express");
    std::cout << "[PASS] SBOM persisted to database\n";

    // Edit SBOM (simulating AddSBOMView edit save action)
    bool editResult = user.editSBOM("P1", "S1", "Express", "4.19.0", 
                                    "MIT", "npm", "Updated web framework");
    assert(editResult == true);
    std::cout << "[PASS] SBOM edited via view action\n";

    // Verify edit persisted
    User verifyEdit("user1", false, "Regular User", "user1@test.com");
    Project* projEdit = verifyEdit.getProject("P1");
    assert(projEdit->SBOMList[0].versionNumber == "4.19.0");
    assert(projEdit->SBOMList[0].description == "Updated web framework");
    std::cout << "[PASS] Edit persisted correctly\n";

    // Test editing non-existent SBOM
    bool editFail = user.editSBOM("P1", "S999", "Fake", "1.0", 
                                  "MIT", "npm", "Does not exist");
    assert(editFail == false);
    std::cout << "[PASS] Edit of non-existent SBOM rejected\n";

    // Test editing SBOM in non-existent project
    bool editFailProject = user.editSBOM("P999", "S1", "Test", "1.0", 
                                         "MIT", "npm", "Bad project");
    assert(editFailProject == false);
    std::cout << "[PASS] Edit of SBOM in non-existent project rejected\n";

    // Add another SBOM and verify count
    user.addSBOM("P1", "S2", "Lodash", "4.17.21", 
                 "MIT", "npm", "Utility library");
    User verifyCount("user1", false, "Regular User", "user1@test.com");
    assert(verifyCount.getProject("P1")->SBOMList.size() == 2);
    std::cout << "[PASS] Multiple SBOMs can be added\n";

    // Edit second SBOM to ensure correct targeting
    user.editSBOM("P1", "S2", "Lodash", "4.17.22", 
                  "MIT", "npm", "Updated utility");
    User verifyS2("user1", false, "Regular User", "user1@test.com");
    assert(verifyS2.getProject("P1")->SBOMList[1].versionNumber == "4.17.22");
    assert(verifyS2.getProject("P1")->SBOMList[0].versionNumber == "4.19.0");
    std::cout << "[PASS] Correct SBOM targeted in edit\n";

    std::cout << "\n[OK] Add/Edit SBOM View Integration - ALL TESTS PASSED\n\n";

    return 0;
}
