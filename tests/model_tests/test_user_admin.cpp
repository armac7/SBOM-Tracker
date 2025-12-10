/*
 * This gtest file will test the user and admin components
 */
#include <cstdio>
#include <fstream>
#include <string>

#include "admin.h"
#include "user.h"
#include "gtest/gtest.h"
bool
fileContainsString(const std::string& filename, const std::string& searchString)
{
    std::ifstream file(filename);
    std::string line;
    if (file.is_open()) {
        while (std::getline(file, line)) {
            if (line.find(searchString) != std::string::npos) {
                return true;
            }
        }
        file.close();
    }
    return false;
}

class UserTest : public ::testing::Test
{
  protected:
    User* user;
    std::string test_username = "testuser";
    std::string test_name = "Test User";
    std::string test_email = "test@example.com";

    void SetUp() override
    {
        user = new User("jdoe", false, "John Doe", "john@example.com");
        std::ofstream users("model/users.txt");
        users.close();
        std::ofstream projects("model/projects.txt");
        projects.close();
        std::ofstream sboms("model/sboms.txt");
        sboms.close();
    }

    void TearDown() override
    {
        delete user;
        std::remove("model/users.txt");
        std::remove("model/projects.txt");
        std::remove("model/sboms.txt");
    }
};

TEST_F(UserTest, UserCanCreateProject)
{
    bool result = user->createProject("p100", "New App", "A cool app");
    EXPECT_TRUE(result);

    EXPECT_GT(user->getProjectCount(), 0);

    EXPECT_TRUE(fileContainsString("model/projects.txt", "p100"));
}

TEST_F(UserTest, UserCanCreateMultipleProjectsWithSBOMS)
{
    bool result = user->createProject("p100", "New App", "A cool app");
    bool result2 = user->createProject("p200", "New App2", "A cool app2");
    bool result3 = user->addSBOM("p100", "sbomID", "componentName", "versionNumber", "licenseType", "source", "desc");
    bool result4 = user->addSBOM("p200", "sbomID", "componentName", "versionNumber", "licenseType", "source", "desc");
    	
    EXPECT_TRUE(result);
    EXPECT_TRUE(result2);
    EXPECT_TRUE(result3);
    EXPECT_TRUE(result4);

    EXPECT_GT(user->getProjectCount(), 0);

    EXPECT_TRUE(fileContainsString("model/projects.txt", "p100"));
    EXPECT_TRUE(fileContainsString("model/projects.txt", "p200"));

    EXPECT_TRUE(fileContainsString("model/sboms.txt", "p100"));
    EXPECT_TRUE(fileContainsString("model/sboms.txt", "p200"));
}

TEST_F(UserTest, CreatDuplicateProject_Fails)
{
    user->createProject("P2", "App 2", "Not a cool app");
    EXPECT_FALSE(user->createProject("P2", "App 2", "Not a cool app"));
    EXPECT_EQ(user->getProjectCount(), 1);
}

TEST_F(UserTest, EditProject_Success)
{
    user->createProject("P001", "OldName", "OldDesc");

    EXPECT_TRUE(user->editProject("P001", "NewName", "NewDesc"));

    Project* p = user->getProject("P001");
    if (p) {
        EXPECT_EQ(p->projectName, "NewName");
        EXPECT_EQ(p->description, "NewDesc");
    }

    EXPECT_TRUE(fileContainsString("model/projects.txt", "NewName"));
}

TEST_F(UserTest, DeleteProject_Success)
{
    user->createProject("P001", "Project1", "Desc1");
    EXPECT_EQ(user->getProjectCount(), 1);

    EXPECT_TRUE(user->deleteProject("P001"));
    EXPECT_EQ(user->getProjectCount(), 0);
    EXPECT_FALSE(fileContainsString("model/projects.txt", "P001"));
}

TEST_F(UserTest, ExportProject_CreatesFile)
{
    user->createProject("P001", "Project1", "Desc1");

    EXPECT_TRUE(user->exportProject("P001"));

    std::ifstream csvFile("P001.csv");
    EXPECT_TRUE(csvFile.good());
    csvFile.close();
    std::remove("P001.csv");
}

// ========= Admin Tests ==============
class AdminTest : public ::testing::Test
{
  protected:
    Admin* admin;

    void SetUp() override
    {
        admin = new Admin("admin1", "Super Admin", "admin@sys.com");
    }

    void TearDown() override { delete admin; }
};

TEST_F(AdminTest, AdminIsAlsoUser)
{
    EXPECT_TRUE(admin->createProject("admin_proj", "Admin Tool", "Internal"));
}
TEST_F(AdminTest, CreateUser_Success)
{
    std::string new_user = "newuser";
    EXPECT_TRUE(admin->createUser(
        new_user, "pass123", false, "New User", "new@test.com"));

    EXPECT_TRUE(fileContainsString("model/users.txt", new_user));
    EXPECT_TRUE(fileContainsString("model/users.txt", "pass123"));
}

TEST_F(AdminTest, CreateUser_Duplicate_Failure)
{
    admin->createUser("user1", "pass", false, "Name", "email");
    EXPECT_FALSE(admin->createUser("user1", "pass2", false, "Name2", "email2"));
}

TEST_F(AdminTest, DeleteUser_Success)
{
    admin->createUser("user1", "pass", false, "Name", "email");
    EXPECT_TRUE(fileContainsString("model/users.txt", "user1"));

    EXPECT_TRUE(admin->deleteUser("user1"));
    EXPECT_FALSE(fileContainsString("model/users.txt", "user1"));
}

TEST_F(AdminTest, DeleteUser_Self_Failure)
{
    EXPECT_FALSE(admin->deleteUser("admin1"));
}

TEST_F(AdminTest, DeleteUser_NonExistent_Failure)
{
    EXPECT_FALSE(admin->deleteUser("ghost_user"));
}
