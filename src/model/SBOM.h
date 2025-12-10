/*
 * Model - This .h file outlines the constructor and associated  methods for
 * a software bill of materials component
 * dgoshea 11/14/2025
 */
#ifndef SBOM_H
#define SBOM_H
#include <string>

struct SBOM
{
    std::string sbomID;
    std::string projectID;
    std::string componentName;
    std::string versionNumber;
    std::string licenseType;
    std::string sourceOrigin;
    std::string description;

    /*
     * Default Constructor for SBOM object
     */
    SBOM();

    /*
     * Custom Constructor for SBOM object
     * Params: const strings for sbomID/name, projectID/name, component name,
     * version number, license type, source origin, and a description of the
     * project
     */
    SBOM(const std::string& sbomID,
         const std::string& projectID,
         const std::string& component,
         const std::string& version,
         const std::string& license,
         const std::string& source,
         const std::string& desc);

    /*
     * Constant method that turns and SBOM struct object into a csv
     * Params: none
     * Returns: string of SBOM attributes
     */
    std::string format() const;

    /*
     * Static Method to parse a csv and put it into an array of strings to
     * create an SBOM struct Params: a comma separated string Return: SBOM
     * struct object
     */
    static SBOM unFormat(const std::string& line); // Parse sbom info
};

#endif // SBOM_H
