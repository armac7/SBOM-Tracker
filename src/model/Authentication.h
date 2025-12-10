/*
 * Authentication.h
 *
 * This class provides user authentication for the SBOM Management System.
 * It validates username/password credentials, enforces password rules,
 * and retrieves the user's role (admin or user) from users.txt.
 *
 * Author: Kenya Lopez
 * Date: Nov 11th 2025
 */
#ifndef AUTHENTICATION_H
#define AUTHENTICATION_H

#include <string>

class Authentication
{
public:
  Authentication();
  int getRole();
  bool authenticateUser(const std::string& username,
                        const std::string& password);

private:
  std::string username_;
  std::string password_;
  int role_;  // 0 = user, 1 = admin
};

#endif
