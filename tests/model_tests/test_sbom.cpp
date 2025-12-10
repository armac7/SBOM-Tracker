/*
 * This test file will test the sbom component
 */

#include "SBOM.h"
#include <gtest/gtest.h>

TEST(SBOMTest, ConstructorSettsValues)
{
    SBOM sbom(
        "sbom1", "project1", "React", "1.0", "MIT", "NPM", "Frontend Lib");
    EXPECT_EQ(sbom.sbomID, "sbom1");
    EXPECT_EQ(sbom.projectID, "project1");
    EXPECT_EQ(sbom.versionNumber, "1.0");
    EXPECT_EQ(sbom.description, "Frontend Lib");
}

TEST(SBOMTest, FormatReturnsCorrectCSV)
{
    SBOM sbom("id1", "pid1", "Comp", "v2", "Lic", "Src", "desc");
    std::string expected_string = "id1,pid1,Comp,v2,Lic,Src,desc";

    EXPECT_EQ(sbom.format(), expected_string);
}

TEST(SBOMTest, UnFormatParsesCorrectly)
{
    std::string csv = "id2,pid,cmp,v2,lic,src,desc";

    SBOM result = SBOM::unFormat(csv);
    EXPECT_EQ(result.sbomID, "id2");
    EXPECT_EQ(result.projectID, "pid");
    EXPECT_EQ(result.componentName, "cmp");
    EXPECT_EQ(result.description, "desc");
}
