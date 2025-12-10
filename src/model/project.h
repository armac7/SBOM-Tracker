/* Model - This .h file outlines the constructor
* and associated methods for a Project component
* dgoshea 11/14/25
*/
#ifndef PROJECT_H
#define PROJECT_H

#include <string>
#include <vector>

#include "SBOM.h"

class Project
{
  public:
    std::string userID;
    std::string projectID;
    std::string projectName;
    std::string description;
    std::vector<SBOM> SBOMList;

    /*
     * Default constructor for a project object
     * Initializes all params to ""
     */
    Project();

    /*
     * Parametric Constructor for a project object
     * Params: const strings for a userID, projectID, project name, and project
     * description
     */
    Project(const std::string& userID,
            const std::string& projectID,
            const std::string& projectName,
            const std::string& description);

    /*
     * Method to add a SBOM to a project and write the sbom into the database
     * (sboms.txt) Params: const strings for a sbomID/name, projectid/name,
     * component name, version number, component name, license type, source
     * origin, and a description of the project Returns: A bool indicating if
     * the operation succeded or not
     */
    bool addSBOM(const std::string& sid,
                 const std::string& pid,
                 const std::string& component,
                 const std::string& version,
                 const std::string& license,
                 const std::string& source,
                 const std::string& desc);
    /*
     * Method to return all the sboms in a project from the database (sboms.txt)
     * Params: const string for the projectid/name to search
     * Returns: A vector of all the SBOMs for a project
     */
    std::vector<SBOM> getSBOM(const std::string& projectID) const;

    /*
     * Method to update an SBOM entry. And rewrite the updated SBOM to the db
     * (sboms.txt) Params: const strings for a sbomID/name, projectid/name,
     * component name, version number, component name, license type, source
     * origin, and a description of the project Returns: A bool indicating if
     * the operation suceeded or not
     */
    bool updateSBOM(const std::string& sid,
                    const std::string& pid,
                    const std::string& component,
                    const std::string& version,
                    const std::string& license,
                    const std::string& source,
                    const std::string& desc);

    /*
     * Method to delete a single SBOM entry by id/name
     * Params: const string for the sbomID/name
     * Returns: A bool indicating if the operation suceeded or not
     */
    bool deleteSBOM(const std::string& sbomID);

    /*
     * Method to delete all SBOM entries for a single project
     * Params: const string for the projectID/name
     * Return: A bool indicating if the operation succeed or not
     */
    bool deleteSBOMSByProject(const std::string& projectID);

    /*
     * Constant method to turn a Project object into a csv
     * Params: none
     * Returns: string of Project attributes
     */
    std::string format() const;

    /*
     * Static method to parse a csv and put into an array of string to create
     * a project object
     * Params: a comma separated string
     * Returns: Project object
     */
    Project unFormat(const std::string& line); // Parse project info
};

#endif // PROJECT_H
