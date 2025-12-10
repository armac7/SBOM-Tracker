/*
 * Model - This file contains the code that implements the variables,
 * constructors, and methods of User.h and how it interacts with the other
 * components within the project.
 * rymcdo 11/15/2025
 */

#include "user.h"
#include "log.h"
#include <string>

std::mutex User::projectFileMutex;
std::mutex User::sbomFileMutex;
std::mutex User::csvFileMutex;

// Helper function to easily check if a project exists, helps prevent code
// reuse. Returns appropriate iterator.
auto
User::doesProjectExist(const std::string& projectID) const
{
    return std::find_if(userProjects.begin(),
                        userProjects.end(),
                        [&](const std::unique_ptr<Project>& p) {
                            return p->projectID == projectID;
                        });
}

// helper function to load projects to userProjects vector for current user
bool
User::loadProjects()
{
    // locks and opens file
    std::lock_guard<std::mutex> lock1(projectFileMutex);
    std::ifstream projects("projects.txt");

    // if file does exist, read it
    if (projects.is_open()) {
        std::string line;

        // loops through file for projects
        while (std::getline(projects, line)) {
            // if this line in projects relates to current user
            if (line.find(this->username) != std::string::npos) {

                // grab line
                std::stringstream stream(line);
                std::string field;
                std::vector<std::string> fields;

                while (std::getline(stream, field, ','))
                    fields.push_back(field);

                // push the project back using fields 0 (userID), 1 (ID), 2
                // (project name), and 3 (project desc)
                userProjects.push_back(std::make_unique<Project>(
                    fields[0], fields[1], fields[2], fields[3]));
            }
        } // end while for projects.txt
    } // end if-open for projects

    // locks and opens file
    std::lock_guard<std::mutex> lock2(sbomFileMutex);
    std::ifstream sboms("sboms.txt");

    // if file does exist, read it
    if (sboms.is_open()) {
        std::string line;
        // grab all the sboms for this project
        while (std::getline(sboms, line)) {
            // for each project in users projects
            for (const auto& proj : userProjects) {
                // if the line is for a project found in this users projects
                if (line.find(proj->projectID) != std::string::npos) {
                    // ProjectID found in SBOM
                    std::stringstream stream(line);
                    std::string field;
                    std::vector<std::string> fields;

                    while (std::getline(stream, field, ',')) {
                        fields.push_back(field);
                    }

                    // create with sbomID, projectID, componentName,
                    // versionNumber, licenseType, sourceOrigin, description
                    proj->SBOMList.push_back(SBOM(fields[0],
                                  fields[1],
                                  fields[2],
                                  fields[3],
                                  fields[4],
                                  fields[5],
								  fields[6]));
                }
            } // end for loop for sboms.txt
        } // end while for sboms.txt
    }

    // always return true
    return true;
}

bool
User::writeProjects()
{
    std::vector<std::string> lines;

    // open file and lock it
    std::lock_guard<std::mutex> lock(projectFileMutex); // locks file
    std::ifstream file("projects.txt");

    // if the file already exists, grab all elements not pertaining to the
    // current user
    if (file.is_open()) {
        std::string line;

        // get every line from file except ones pertaining to current user
        while (std::getline(file, line)) {
            if (line.empty())
                continue;

            std::stringstream ss(line);
            std::string lineUserID;

            if (std::getline(ss, lineUserID, ',')) {
                if (lineUserID != this->username)
                    lines.push_back(line);
            }
        }
        file.close();
    }

    // push back all the current users projects
    for (const auto& proj : userProjects) {
        std::stringstream projInfo;
        projInfo << proj->format() << "," << this->name << "," << this->email;
        lines.push_back(projInfo.str());
    }

    // writes the new list of projects to file
    std::ofstream out("projects.txt");
    for (const auto& info : lines)
        out << info << "\n";
    return true;
}

bool
User::createProject(const std::string& projectID,
                    const std::string& projectName,
                    const std::string& projectDesc)
{
    // grabs iterators for any projects that may exist with the given ID and
    // Name
    auto idExists = doesProjectExist(projectID);
    auto nameExists = std::find_if(userProjects.begin(),
                                   userProjects.end(),
                                   [&](const std::unique_ptr<Project>& p) {
                                       return p->projectName == projectName;
                                   });

    // if ID and Name doesn't already exist in userProjects, create it.
    if (idExists == userProjects.end() && nameExists == userProjects.end()){
        userProjects.push_back(std::make_unique<Project>(
            this->username, projectID, projectName, projectDesc));
    }
    else
        return false;

    // write the project to file
    return writeProjects();
}

bool
User::editProject(const std::string& projectID,
                  const std::string& projectName,
                  const std::string& projectDesc)
{
    auto projectIndex = doesProjectExist(projectID);

    if (projectIndex != userProjects.end()) {
        (*projectIndex)->projectName = projectName;
        (*projectIndex)->description = projectDesc;

        return writeProjects();
	eventLog log(this->username, "Edit", projectID);
	log.recordLogs();
    } else
        return false;
    // project doesn't exist
}

bool
User::deleteProject(const std::string& projectID)
{
    auto projectIndex = doesProjectExist(projectID);
    if (projectIndex != userProjects.end()) {
        (*projectIndex)->deleteSBOMSByProject(projectID);
        userProjects.erase(projectIndex);
        writeProjects();
	eventLog log(this->username, "Delete", projectID);
	log.recordLogs();
        return true;
    }

    return false;
}

bool
User::exportProject(const std::string& projectID)
{
    std::vector<std::string> info;

    // adds project to info to export
    auto it = doesProjectExist(projectID);
    if (it == userProjects.end())
        return false;

    std::stringstream projInfo;
    projInfo << (*it)->projectID << "," << (*it)->projectName << ","
             << (*it)->description << "," << this->email;
    info.push_back(projInfo.str());

    // grabs all SBOM entries for the given project
    std::ifstream sboms("sboms.txt");
    if (sboms.is_open()) {
        std::string line;
        while (std::getline(sboms, line)) {
            // if the current line pertains to the desired project
            if (line.find(projectID) != std::string::npos) {
                // ProjectID found in SBOM
                std::stringstream stream(line);
                std::string field;
                std::vector<std::string> fields;

                while (std::getline(stream, field, ',')) {
                    // add everything but the projectID to the fields vector
                    if (field != projectID)
                        fields.push_back(field);
                }

                // field[0] = sbomID, 1 = name, 2 = ver number, 3 = license
                // type, 4 = source origin, 5 = description
                std::stringstream SBOMinfo;
                SBOMinfo << fields[1] << "," << fields[2] << "," << fields[3]
                         << "," << fields[4] << "," << fields[5];
                info.push_back(SBOMinfo.str());
            }
        } // end while for sboms.txt
    }

    std::lock_guard<std::mutex> lock(csvFileMutex); // locks file
    std::stringstream outFileName;
    outFileName << projectID << ".csv";
    std::ofstream out(outFileName.str());
    for (const auto& in : info)
        out << in << "\n";

    eventLog log(this->username, "Export", projectID);
    log.recordLogs();
    return true;
}

bool
User::addSBOM(const std::string& projectID,
              const std::string& sbomID,
              const std::string& componentName,
              const std::string& versionNumber,
              const std::string& licenseType,
              const std::string& sourceOrigin,
              const std::string& description)
{
    auto projectIndex = doesProjectExist(projectID);
    if (projectIndex != userProjects.end()) {
        if ((*projectIndex)
                ->addSBOM(sbomID,
                          projectID,
                          componentName,
                          versionNumber,
                          licenseType,
                          sourceOrigin,
                          description))
		{
			eventLog log(this->username, "Create", sbomID);
			log.recordLogs();
            return true;
		}
        // "SBOM created"
        else
		{
            return false;
		}
        // "SBOM creation failed"
    } else
	{
        return false;
	}
    // "Project doesn't exist"
}

bool
User::deleteSBOM(const std::string& projectID, const std::string& sbomID)
{
    auto projectIndex = doesProjectExist(projectID);

    if (projectIndex != userProjects.end()) {
        if ((*projectIndex)->deleteSBOM(sbomID))
		{
			eventLog log(this->username, "Delete", sbomID);
			log.recordLogs();
            return true;
		}
        // "SBOM deleted"
        else
            return false;
        // "SBOM deletion failed"
    } else
        return false;
    // "Project doesn't exist"
}

bool
User::editSBOM(const std::string& projectID,
               const std::string& sbomID,
               const std::string& componentName,
               const std::string& versionNumber,
               const std::string& licenseType,
               const std::string& sourceOrigin,
               const std::string& description)
{
    auto projectIndex = doesProjectExist(projectID);

    if (projectIndex != userProjects.end()) {
        if ((*projectIndex)
                ->updateSBOM(sbomID,
                             projectID,
                             componentName,
                             versionNumber,
                             licenseType,
                             sourceOrigin,
                             description))
		{
			eventLog log(this->username, "Edit", sbomID);
			log.recordLogs();
            return true;
		}
        // "SBOM edited"
        else
            return false;
        // "SBOM edit failed"
    } else
        return false;
    // "Project doesn't exist"
}


size_t
User::getProjectCount() const
{
    return userProjects.size();
}

// functions for testing purposes
Project*
User::getProject(const std::string& projectID)
{
    for (auto& p : userProjects)
        if (p && p->projectID == projectID)
            return p.get();
    return nullptr;
}

const Project*
User::getProject(const std::string& projectID) const
{
    for (const auto& p : userProjects)
        if (p && p->projectID == projectID)
            return p.get();
    return nullptr;
}
