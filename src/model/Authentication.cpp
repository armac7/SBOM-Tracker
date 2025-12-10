/*
 * Authentication.cpp
 *
 * Implements the Authentication class. The authenticateUser() method checks
 * password requirements, compares the provided credentials to users.txt, and
 * assigns the correct role to the user upon successful login.
 *
 * Author: Kenya Lopez
 * Date: December 2025
 */

#include "Authentication.h"
#include <fstream>
#include <sstream>
#include <cctype>

Authentication::Authentication()
{
  role_ = 0;
}

int
Authentication::getRole()
{
  return role_;
}

bool
Authentication::authenticateUser(const std::string& user,
                                 const std::string& pass)
{
  username_ = user;
  password_ = pass;

  // password requirements
  if (pass.length() < 8 || pass.length() > 12) {
    return false;
  }

  if (pass == user) {
    return false;
  }

  bool hasUpper = false;
  bool hasLower = false;
  bool hasDigit = false;
  bool hasSymbol = false;

  for (size_t i = 0; i < pass.length(); i++) {
    char c = pass[i];

    if (std::isupper(c)) {
      hasUpper = true;
    }
    if (std::islower(c)) {
      hasLower = true;
    }
    if (std::isdigit(c)) {
      hasDigit = true;
    }
    if (!std::isupper(c) && !std::islower(c) && !std::isdigit(c)) {
      hasSymbol = true;
    }
  }

  if (!hasUpper || !hasLower || !hasDigit || !hasSymbol) {
    return false;
  }

  std::ifstream inFile("users.txt");
  if (!inFile.is_open()) {
    return false;
  }

  std::string line;
  while (std::getline(inFile, line)) {
    std::istringstream iss(line);

    std::string fileUser, filePass, roleStr, fullName, email;

    std::getline(iss, fileUser, ',');
    std::getline(iss, filePass, ',');
    std::getline(iss, roleStr, ',');
    std::getline(iss, fullName, ',');
    std::getline(iss, email, ',');

    if (fileUser == user && filePass == pass) {
      role_ = std::stoi(roleStr);
      return true;
    }
  }

  return false;
}

