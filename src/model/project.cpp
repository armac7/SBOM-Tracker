#include "project.h"
#include <fstream>
#include <mutex>
#include <vector>

std::mutex mtx;
Project::Project(const std::string& uid,
                 const std::string& id,
                 const std::string& name,
                 const std::string& desc) :
    userID(uid), projectID(id), projectName(name), description(desc)
{
}

bool
Project::addSBOM(const std::string& sid,
                 const std::string& pid,
                 const std::string& component,
                 const std::string& version,
                 const std::string& license,
                 const std::string& source,
                 const std::string& description)
{
    try {
        std::lock_guard<std::mutex> lock(mtx);
        SBOM newSBOM{
            sid, pid, component, version, license, source, description};
        std::ifstream in("sboms.txt");
        if (! in.is_open())
            return false;

        std::ofstream out("sboms.txt", std::ios::app); // append
        if (! out.is_open())
            return false;
        out << newSBOM.format() << "\n";
        return true;
    } catch (const std::exception& e) {
        return false;
    }
}

std::vector<SBOM>
Project::getSBOM(const std::string& projectID) const
{
    try {
        std::vector<SBOM> sboms;
        std::ifstream in("sboms.txt");
        std::string line;
        while (std::getline(in, line)) {
            SBOM s = SBOM::unFormat(line);
            if (s.projectID == projectID)
                sboms.push_back(s);
        }
        return sboms;
    } catch (const std::exception& e) {
        return std::vector<SBOM>();
    }
}

bool
Project::updateSBOM(const std::string& sid,
                    const std::string& pid,
                    const std::string& component,
                    const std::string& version,
                    const std::string& license,
                    const std::string& source,
                    const std::string& description)
{

    try {
        SBOM newSBOM{
            sid, pid, component, version, license, source, description};
        std::ifstream in("sboms.txt");
        if (! in.is_open())
            return false;

        std::vector<SBOM> allSBOMS;
        std::string line;
        bool found = false;

        while (std::getline(in, line)) {
            SBOM s = SBOM::unFormat(line);
            if (s.sbomID == newSBOM.sbomID) {
                allSBOMS.push_back(newSBOM);
                found = true;
            } else {
                allSBOMS.push_back(s);
            }
        }
        in.close();
        if (! found)
            return false;

        std::lock_guard<std::mutex> lock(mtx);
        std::ofstream out("sboms.txt", std::ios::trunc);
        for (SBOM& s : allSBOMS) {
            out << s.format() << "\n";
        }
        return true;
    } catch (const std::exception& e) {
        return false;
    }
}

bool
Project::deleteSBOM(const std::string& sbomID)
{
    try {
        std::ifstream in("sboms.txt");
        if (! in.is_open())
            return false;

        std::lock_guard<std::mutex> lock(mtx);
        std::ofstream out("sboms_temp.txt");
        std::string line;
        while (std::getline(in, line)) {
            SBOM s = SBOM::unFormat(line);
            if (s.sbomID != sbomID)
                out << line << "\n";
        }
        in.close();
        out.close();
        std::remove("sboms.txt");
        std::rename("sboms_temp.txt", "sboms.txt");
        return true;
    } catch (const std::exception& e) {
        return false;
    }
}

bool
Project::deleteSBOMSByProject(const std::string& projectID)
{
    try {
        std::ifstream in("sboms.txt");
        if (! in.is_open())
            return false;

        std::lock_guard<std::mutex> lock(mtx);
        std::ofstream out("sboms_temp.txt");
        std::string line;
        while (std::getline(in, line)) {
            SBOM s = SBOM::unFormat(line);
            if (s.projectID != projectID)
                out << line << "\n";
        }
        in.close();
        out.close();
        std::remove("sboms.txt");
        std::rename("sboms_temp.txt", "sboms.txt");
        return true;
    } catch (std::exception& e) {
        return false;
    }
}

std::string
Project::format() const
{
    return userID + "," + projectID + "," + projectName + "," + description;
}

Project
Project::unFormat(const std::string& line)
{
    size_t prev = 0, pos;
    std::string parts[4];
    int index = 0;

    while ((pos = line.find(",", prev)) != std::string::npos && index < 4) {
        parts[index++] = line.substr(prev, pos - prev);
        prev = pos + 1;
    }

    parts[index] = line.substr(prev);

    Project p(parts[0], parts[1], parts[2], parts[3]);
    return p;
}
