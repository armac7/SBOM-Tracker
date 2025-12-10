/*
 * Model - Implementation for the SBOM class data
 * dgoshea 11/14/2025
 */
#include "SBOM.h"
SBOM::SBOM() :

    sbomID(""), projectID(""), componentName(""), versionNumber(""),
    licenseType(""), sourceOrigin(""), description("")
{
}

SBOM::SBOM(const std::string& sid,
           const std::string& pid,
           const std::string& component,
           const std::string& version,
           const std::string& license,
           const std::string& source,
           const std::string& desc) :
    sbomID(sid), projectID(pid), componentName(component),
    versionNumber(version), licenseType(license), sourceOrigin(source),
    description(desc)
{
}

std::string
SBOM::format() const
{
    return sbomID + "," + projectID + "," + componentName + "," +
           versionNumber + "," + licenseType + "," + sourceOrigin + "," +
           description;
}

SBOM
SBOM::unFormat(const std::string& line)
{
    SBOM s;
    size_t prev = 0, pos;
    std::string parts[7];
    int index = 0;

    while ((pos = line.find(",", prev)) != std::string::npos && index < 6) {
        parts[index++] = line.substr(prev, pos - prev);
        prev = pos + 1;
    }

    parts[index] = line.substr(prev);

    s.sbomID = parts[0];
    s.projectID = parts[1];
    s.componentName = parts[2];
    s.versionNumber = parts[3];
    s.licenseType = parts[4];
    s.sourceOrigin = parts[5];
    s.description = parts[6];
    return s;
}
