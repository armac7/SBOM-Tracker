/*
 * Implementation for the Admin class
 * author: aurich 11/24/2025 (edited)
*/
#include "admin.h"
#include "log.h"

#include <algorithm>
#include <fstream>
#include <sstream>
#include <stdexcept>

std::mutex User::userFileMutex;

// constructor that initializes Admin as a User with admin privileges
Admin::Admin(std::string username, std::string fullName, std::string email) :
    User(username, true, fullName, email)
{
}

// creates a new user and stores it in users.txt
// ensure that in driver we are using getline to account for white space in full
// name
bool
Admin::createUser(std::string username,
                  std::string password,
                  bool isAdmin,
                  std::string fullName,
                  std::string email)
{
    // Validate username and password
    if (username.empty() || password.empty()) {
        return false;
    }

    // Check if username already exists
    std::ifstream inFile("users.txt");
    if (inFile.is_open()) {
        std::string line;
        while (std::getline(inFile, line)) {
            std::istringstream iss(line);
            std::string existingUser;
            if (std::getline(iss, existingUser, ',')) {
                if (existingUser == username) {
                    inFile.close();
                    return false; // username already exists
                }
            }
        }
        inFile.close();
    }

    // Lock mutex for safe file access
    std::lock_guard<std::mutex> lock(userFileMutex);

    // Append new user to users.txt
    // Format: username,password,isAdmin,fullName,email
    std::ofstream outFile("users.txt", std::ios::app);
    if (! outFile.is_open()) {
        return false;
    }

    outFile << username << "," << password << "," << (isAdmin ? "1" : "0")
            << "," << fullName << "," << email << std::endl;
    outFile.close();

    // Log the action
    eventLog log(this->username, "Create", username);
    log.recordLogs();
    return true;
}

bool
Admin::deleteUser(std::string username)
{
    if (username.empty()) {
        return false;
    }

    // prevent admin from deleting themselves
    if (username == this->username) {
        return false;
    }

    std::ifstream inFile("users.txt");
    if (! inFile.is_open()) {
        return false;
    }

    std::vector<std::string> users;
    std::string line;
    bool userFound = false;

    // read all users except the one to delete
    while (std::getline(inFile, line)) {
        std::istringstream iss(line);
        std::string currentUser;
        if (std::getline(iss, currentUser, ',')) {
            if (currentUser == username) {
                userFound = true;
                continue; // skip this user(delete)
            }
        }
        users.push_back(line);
    }
    inFile.close();

    if (! userFound) {
        return false;
    }

    // Lock mutex for safe file access
    std::lock_guard<std::mutex> lock(userFileMutex);

    // write remaining users back to file
    std::ofstream outFile("users.txt");
    if (! outFile.is_open()) {
        return false;
    }

    for (const auto& user : users) {
        outFile << user << std::endl;
    }
    outFile.close();

    // Log the action
    eventLog log(this->username, "Delete", username);
    log.recordLogs();

    return true;
}
