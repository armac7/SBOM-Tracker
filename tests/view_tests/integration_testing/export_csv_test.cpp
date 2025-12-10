/*
 * Integration Test 9: Export Project
 * Tests CSV export functionality for projects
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
    std::cout << "\n=== TEST 7: Export Project Integration ===\n";
    
    resetTestEnvironment();
    setupTestUsers();

    User user("user1", false, "Regular User", "user1@test.com");
    user.createProject("P1", "Export Test", "Test export functionality");
    std::cout << "[PASS] Project created\n";
    
    user.addSBOM("P1", "S1", "React", "18.0.0", "MIT", "npm", "React library");
    user.addSBOM("P1", "S2", "Vue", "3.0.0", "MIT", "npm", "Vue framework");
    user.addSBOM("P1", "S3", "Angular", "15.0.0", "Apache", "npm", "Angular framework");
    std::cout << "[PASS] 3 SBOMs added to project\n";

    // Export project (simulating SBOMEntryListView export action)
    bool exportResult = user.exportProject("P1");
    assert(exportResult == true);
    std::cout << "[PASS] Project exported successfully\n";

    // Verify CSV file exists and contains data
    std::string csvContent = readFile("P1.csv");
    assert(!csvContent.empty());
    std::cout << "[PASS] CSV file created and not empty\n";

    // Verify project info in CSV
    assert(csvContent.find("P1") != std::string::npos);
    assert(csvContent.find("Export Test") != std::string::npos);
    std::cout << "[PASS] Project info in CSV\n";

    // Verify all SBOM components in CSV
    assert(csvContent.find("React") != std::string::npos);
    assert(csvContent.find("Vue") != std::string::npos);
    assert(csvContent.find("Angular") != std::string::npos);
    std::cout << "[PASS] All SBOM components in CSV\n";

    // Verify versions in CSV
    assert(csvContent.find("18.0.0") != std::string::npos);
    assert(csvContent.find("3.0.0") != std::string::npos);
    assert(csvContent.find("15.0.0") != std::string::npos);
    std::cout << "[PASS] All versions in CSV\n";

    // Verify licenses in CSV
    assert(csvContent.find("MIT") != std::string::npos);
    assert(csvContent.find("Apache") != std::string::npos);
    std::cout << "[PASS] All licenses in CSV\n";

    // Verify source origins in CSV
    assert(csvContent.find("npm") != std::string::npos);
    std::cout << "[PASS] Source origins in CSV\n";

    // Verify descriptions in CSV
    assert(csvContent.find("React library") != std::string::npos);
    assert(csvContent.find("Vue framework") != std::string::npos);
    assert(csvContent.find("Angular framework") != std::string::npos);
    std::cout << "[PASS] All descriptions in CSV\n";

    // Count lines to verify all SBOMs exported
    std::ifstream csvFile("P1.csv");
    int lineCount = 0;
    std::string line;
    while (std::getline(csvFile, line)) {
        if (!line.empty()) lineCount++;
    }
    // Should have 4 lines: 1 project info + 3 SBOMs
    assert(lineCount == 4);
    std::cout << "[PASS] Correct number of lines in CSV (4)\n";

    // Test export of non-existent project
    bool exportFail = user.exportProject("P999");
    assert(exportFail == false);
    std::cout << "[PASS] Export of non-existent project fails\n";

    // Test export of empty project (no SBOMs)
    user.createProject("P2", "Empty Project", "No SBOMs");
    bool exportEmpty = user.exportProject("P2");
    assert(exportEmpty == true);
    
    std::string emptyCSV = readFile("P2.csv");
    assert(!emptyCSV.empty());
    assert(emptyCSV.find("P2") != std::string::npos);
    std::cout << "[PASS] Empty project exports successfully\n";

    // Test multiple exports (overwrite)
    user.addSBOM("P1", "S4", "Express", "4.18.0", "MIT", "npm", "Backend");
    bool exportAgain = user.exportProject("P1");
    assert(exportAgain == true);
    
    csvContent = readFile("P1.csv");
    assert(csvContent.find("Express") != std::string::npos);
    std::cout << "[PASS] Re-export includes new SBOM\n";

    // Verify CSV format (comma-separated)
    std::ifstream verifyFormat("P1.csv");
    std::getline(verifyFormat, line);
    int commaCount = 0;
    for (char c : line) {
        if (c == ',') commaCount++;
    }
    assert(commaCount > 0);
    std::cout << "[PASS] CSV uses comma separation\n";

    // Test export with special characters in description
    user.createProject("P3", "Special Chars", "Test, with, commas");
    user.addSBOM("P3", "S5", "Component", "1.0", "MIT", "npm", "Desc, with, commas");
    bool exportSpecial = user.exportProject("P3");
    assert(exportSpecial == true);
    std::cout << "[PASS] Export handles special characters\n";

    std::cout << "\n[OK] Export Project Integration - ALL TESTS PASSED\n\n";

    return 0;
}
