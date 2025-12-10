/*
 * This gtest file will test the project component
 */

#include "project.h"
#include <cstdio>
#include <fstream>
#include <gtest/gtest.h>

class ProjectTest : public ::testing::Test
{
  protected:
    Project* proj;

    void SetUp() override
    {
        proj = new Project("user1", "proj1", "Test Project", "Description");
	std::ofstream sboms("model/sboms.txt");
	sboms.close();
    }

    void Teardown()
    {
        delete proj;
        std::remove("model/sboms.txt");
    }
};

TEST_F(ProjectTest, AddSBOMAddsSBOM)
{
    bool success = proj->addSBOM(
        "s1", "proj1", "Component1", "v1", "MIT", "Web", "Description");
    EXPECT_TRUE(success);

    std::vector<SBOM> vec = proj->getSBOM("proj1");
    EXPECT_FALSE(vec.empty());
}

TEST_F(ProjectTest, DeleteSBOMDeletesSBOM)
{
    proj->addSBOM(
        "s1", "proj1", "Component1", "v1", "MIT", "Web", "Description");
    bool deleted = proj->deleteSBOM("s1");
    EXPECT_TRUE(deleted);
}

TEST_F(ProjectTest, DeleteSBOMsDeletesAllProjectSBOMs)
{
    proj->addSBOM(
        "s1", "proj1", "Component1", "v1", "MIT", "Web", "Description");
    proj->addSBOM(
        "s2", "proj1", "Component2", "v2", "MIT", "Web", "Description2");
    proj->addSBOM(
        "s3", "proj2", "Component2", "v2", "MIT", "Web", "Description2");
    bool deleted = proj->deleteSBOMSByProject("proj1");
    EXPECT_TRUE(deleted);

    std::vector<SBOM> vec = proj->getSBOM("proj1");
    EXPECT_TRUE(vec.empty());

    std::vector<SBOM> vec2 = proj->getSBOM("proj2");
    EXPECT_TRUE(vec.empty());
}

TEST_F(ProjectTest, CheckFormat)
{
    std::string csv = "user1,proj1,Test Project,Description";
    EXPECT_EQ(proj->format(), csv);
}

TEST_F(ProjectTest, CheckUnFormatParsesCorrectly)
{
    std::string csv = "user1,proj1,Test Project,Description";
    Project prj = proj->unFormat(csv);
    EXPECT_EQ(prj.projectID, proj->projectID);
    EXPECT_EQ(prj.description, proj->description);
}
TEST_F(ProjectTest, UpdateSBOM_SuccessfullyUpdatesFields)
{
    bool added = proj->addSBOM(
        "sbom_001", "proj1", "React", "16.0", "MIT", "NPM", "UI Lib");
    ASSERT_TRUE(added) << "Setup failed: Could not add initial SBOM.";

    bool updated = proj->updateSBOM(
        "sbom_001", "proj1", "React", "18.0", "MIT", "NPM", "Updated UI Lib");

    EXPECT_TRUE(updated);

    std::vector<SBOM> list = proj->getSBOM("proj1");

    auto it = std::find_if(list.begin(), list.end(), [](const SBOM& s) {
        return s.sbomID == "sbom_001";
    });

    ASSERT_NE(it, list.end()) << "The SBOM was lost after update.";
    EXPECT_EQ(it->versionNumber, "18.0");         // Check the changed value
    EXPECT_EQ(it->description, "Updated UI Lib"); // Check another changed value
}

TEST_F(ProjectTest, UpdateSBOM_ReturnsFalseIfIDNotFound)
{
    proj->addSBOM("sbom_999", "proj1", "Other", "1.0", "MIT", "Web", "Desc");

    bool result = proj->updateSBOM("sbom_that_doesn't_exist",
                                   "proj1",
                                   "Ghost",
                                   "0.0",
                                   "None",
                                   "None",
                                   "Desc");
    EXPECT_FALSE(result);
}
