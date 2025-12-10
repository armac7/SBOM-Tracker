/*
 * Model - This is a .h file outlining the variables, constructors, and methods
 * regarding the creation of a User object.
 * rymcdo 11/15/2025
 */

#ifndef USER_H
#define USER_H

#include "SBOM.h"
#include "project.h"

#include <algorithm>
#include <format>
#include <fstream>
#include <iostream>
#include <memory>
#include <mutex>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

class User
{
  protected:
    // important class variables
    std::string username;
    bool isAdmin;
    std::string name;
    std::string email;
    std::vector<std::unique_ptr<Project>> userProjects;

    // used for file locking
    static std::mutex userFileMutex;
    static std::mutex projectFileMutex;
    static std::mutex sbomFileMutex;
    static std::mutex csvFileMutex;

    // Returns iterator to project or end()
    auto doesProjectExist(const std::string& projectID) const;

    // helper functions
    bool loadProjects();
    bool writeProjects();

  public:
    /*
     * No default constructure for the User object, must use one that passes
     * arguements.
     */
    User() = delete;

    /*
     * Main constructor for a User object.
     * Params: strings for a users username, full name, and email and a bool for
     * whether or not the user is an admin. Runs loadProjects to make sure the
     * current user has all their projects pre-intialized.
     */
    User(const std::string& username,
         bool isAdmin,
         const std::string& name,
         const std::string& email) :
        username(username), isAdmin(isAdmin), name(name), email(email)
    {
        loadProjects();
    };

    /*
     * Method to create a project, write the project to the database, and push
     * it back to userProjects for easy access and mutation. Params: strings for
     * a project ID/name/description.
     */
    bool createProject(const std::string& projectID,
                       const std::string& projectName,
                       const std::string& projectDesc);

    /*
     * Method to edit the details of a given project that the current user owns,
     * edits the one in userProjects and writes it to the database. Params:
     * strings for a project ID/name/description.
     */
    bool editProject(const std::string& projectID,
                     const std::string& projectName,
                     const std::string& projectDesc);

    /*
     * Method to delete a project from the users owned projects, updates the
     * userProjects and rewrites the database to reflect the change. Params:
     * string for a projects ID to search for, find, and delete.
     */
    bool deleteProject(const std::string& projectID);

    /*
     * Method to convert the given project into a CSV file containing the
     * project information and all its owned SBOM entries. Params: string for a
     * projects ID to search for, find, and write to a .CSV file (with all the
     * SBOM entries).
     */
    bool exportProject(const std::string& projectID);

    /*
     * Interface between front and back end. Passes everything to the desired
     * project so it can add the SBOM to its list and write to file. Params:
     * strings for a projects ID and for an SBOMs id/name/version number/license
     * type/source origin/description.
     */
    bool addSBOM(const std::string& projectID,
                 const std::string& sbomID,
                 const std::string& componentName,
                 const std::string& versionNumber,
                 const std::string& licenseType,
                 const std::string& sourceOrigin,
                 const std::string& description);

    /*
     * Interface between front and back end. Passes necessary info to the
     * desired project so it can delete the SBOM from its list and write to
     * file. Params: strings for a projects ID and for an SBOMs ID.
     */
    bool deleteSBOM(const std::string& projectID, const std::string& sbomID);

    /*
     * Interface between front and back end. Passes necessary info to the
     * desired project so it can delete the SBOM form its list and write to
     * file. Params: strings for a projects ID and for an SBOMs ID/name/version
     * number/ license type/source origin/description.
     */
    bool editSBOM(const std::string& projectID,
                  const std::string& sbomID,
                  const std::string& componentName,
                  const std::string& versionNumber,
                  const std::string& licenseType,
                  const std::string& sourceOrigin,
                  const std::string& description);

    // backend functions mainly for testing purposes
    Project* getProject(const std::string& projectID);
    const Project* getProject(const std::string& projectID) const;
    size_t getProjectCount() const;
};

#endif // USER_H
