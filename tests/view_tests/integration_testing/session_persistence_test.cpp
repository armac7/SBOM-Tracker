/*
 * Integration Test 10: Session Persistence
 * Simulates user logout/login and verifies data persistence
 */

#include <cassert>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "model/Authentication.h"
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
    std::cout << "\n=== TEST 8: Session Persistence Simulation ===\n";
    
    resetTestEnvironment();
    setupTestUsers();

    // ========== SESSION 1: User Login and Creates Data ==========
    std::cout << "\n--- Session 1: Login and Create Data ---\n";
    
    {
        Authentication auth;
        bool loginResult = auth.authenticateUser("user1", "User123!");
        assert(loginResult == true);
        assert(auth.getRole() == 0);
        std::cout << "[PASS] User1 authenticated\n";
        
        User sessionUser("user1", false, "Regular User", "user1@test.com");
        sessionUser.createProject("P1", "Session Project", "Created in session");
        sessionUser.addSBOM("P1", "S1", "React", "18.0.0", "MIT", "npm", "Library");
        
        assert(sessionUser.getProjectCount() == 1);
        std::cout << "[PASS] Session 1: Project and SBOM created\n";
        
        // Simulate logout (object goes out of scope)
        std::cout << "[INFO] User1 logged out (session ended)\n";
    }

    // ========== SESSION 2: Same User Logs Back In ==========
    std::cout << "\n--- Session 2: Re-login Same User ---\n";
    
    {
        Authentication auth;
        bool loginResult = auth.authenticateUser("user1", "User123!");
        assert(loginResult == true);
        std::cout << "[PASS] User1 re-authenticated\n";
        
        User newSessionUser("user1", false, "Regular User", "user1@test.com");
        assert(newSessionUser.getProjectCount() == 1);
        std::cout << "[PASS] Session 2: Previous project loaded\n";
        
        Project* proj = newSessionUser.getProject("P1");
        assert(proj != nullptr);
        assert(proj->projectName == "Session Project");
        assert(proj->SBOMList.size() == 1);
        assert(proj->SBOMList[0].componentName == "React");
        std::cout << "[PASS] Session 2: All data persisted correctly\n";
        
        // Modify data in this session
        newSessionUser.addSBOM("P1", "S2", "Vue", "3.0.0", "MIT", "npm", "Framework");
        newSessionUser.createProject("P2", "Second Project", "Added in session 2");
        
        assert(newSessionUser.getProjectCount() == 2);
        std::cout << "[PASS] Session 2: Added new project and SBOM\n";
    }

    // ========== SESSION 3: Verify Changes Persisted ==========
    std::cout << "\n--- Session 3: Verify Persistence ---\n";
    
    {
        Authentication auth;
        auth.authenticateUser("user1", "User123!");
        
        User verifyUser("user1", false, "Regular User", "user1@test.com");
        assert(verifyUser.getProjectCount() == 2);
        std::cout << "[PASS] Session 3: Both projects exist\n";
        
        Project* p1 = verifyUser.getProject("P1");
        assert(p1->SBOMList.size() == 2);
        std::cout << "[PASS] Session 3: Both SBOMs in P1\n";
        
        Project* p2 = verifyUser.getProject("P2");
        assert(p2 != nullptr);
        assert(p2->projectName == "Second Project");
        std::cout << "[PASS] Session 3: Second project persisted\n";
    }

    // ========== SESSION 4: Different User Login ==========
    std::cout << "\n--- Session 4: Different User ---\n";
    
    {
        Authentication auth;
        bool loginResult = auth.authenticateUser("user2", "User456!");
        assert(loginResult == true);
        assert(auth.getRole() == 0);
        std::cout << "[PASS] User2 authenticated\n";
        
        User user2Session("user2", false, "Another User", "user2@test.com");
        assert(user2Session.getProjectCount() == 0);
        std::cout << "[PASS] Session 4: User2 sees no projects (isolated)\n";
        
        // User2 creates their own data
        user2Session.createProject("P3", "User2 Project", "User2's data");
        assert(user2Session.getProjectCount() == 1);
        std::cout << "[PASS] Session 4: User2 created their project\n";
    }

    // ========== SESSION 5: User1 Logs Back, Verify Isolation ==========
    std::cout << "\n--- Session 5: Verify Isolation ---\n";
    
    {
        Authentication auth;
        auth.authenticateUser("user1", "User123!");
        
        User user1Again("user1", false, "Regular User", "user1@test.com");
        assert(user1Again.getProjectCount() == 2);
        assert(user1Again.getProject("P3") == nullptr);
        std::cout << "[PASS] Session 5: User1 still isolated from User2\n";
    }

    // ========== SESSION 6: Admin Login ==========
    std::cout << "\n--- Session 6: Admin Session ---\n";
    
    {
        Authentication auth;
        bool loginResult = auth.authenticateUser("admin", "Admin123!");
        assert(loginResult == true);
        assert(auth.getRole() == 1);
        std::cout << "[PASS] Admin authenticated with role=1\n";
        
        // Admin view would show all projects, but User object still filters
        User adminAsUser("admin", true, "Admin User", "admin@test.com");
        assert(adminAsUser.getProjectCount() == 0);
        std::cout << "[PASS] Session 6: Admin has no personal projects\n";
    }

    // ========== SESSION 7: Edit Data and Re-verify ==========
    std::cout << "\n--- Session 7: Edit and Re-verify ---\n";
    
    {
        Authentication auth;
        auth.authenticateUser("user1", "User123!");
        
        User editUser("user1", false, "Regular User", "user1@test.com");
        
        bool editResult = editUser.editProject("P1", "Updated Project", "New description");
        assert(editResult == true);
        std::cout << "[PASS] Session 7: Project edited\n";
        
        bool editSBOM = editUser.editSBOM("P1", "S1", "React", "18.2.0", 
                                          "MIT", "npm", "Updated library");
        assert(editSBOM == true);
        std::cout << "[PASS] Session 7: SBOM edited\n";
    }

    // ========== SESSION 8: Final Verification ==========
    std::cout << "\n--- Session 8: Final Verification ---\n";
    
    {
        Authentication auth;
        auth.authenticateUser("user1", "User123!");
        
        User finalUser("user1", false, "Regular User", "user1@test.com");
        
        Project* p1 = finalUser.getProject("P1");
        assert(p1->projectName == "Updated Project");
        assert(p1->description == "New description");
        assert(p1->SBOMList[0].versionNumber == "18.2.0");
        assert(p1->SBOMList[0].description == "Updated library");
        
        std::cout << "[PASS] Session 8: All edits persisted\n";
    }

    // ========== SESSION 9: Delete Data ==========
    std::cout << "\n--- Session 9: Delete Data ---\n";
    
    {
        User deleteUser("user1", false, "Regular User", "user1@test.com");
        
        bool deleteResult = deleteUser.deleteProject("P2");
        assert(deleteResult == true);
        std::cout << "[PASS] Session 9: Project deleted\n";
    }

    // ========== SESSION 10: Verify Deletion ==========
    std::cout << "\n--- Session 10: Verify Deletion ---\n";
    
    {
        User verifyDelete("user1", false, "Regular User", "user1@test.com");
        
        assert(verifyDelete.getProjectCount() == 1);
        assert(verifyDelete.getProject("P2") == nullptr);
        assert(verifyDelete.getProject("P1") != nullptr);
        
        std::cout << "[PASS] Session 10: Deletion persisted\n";
    }

    std::cout << "\n[OK] Session Persistence Simulation - ALL TESTS PASSED\n\n";

    return 0;
}
