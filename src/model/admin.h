/*
 * Admin - This .h file outlines the constructor and methods for
 * users with admin priveldges. Admins are able to create and delete
 * users and view the user log.
 * author: aurich 11/24/2025 (edited)
 */

#ifndef ADMIN_H
#define ADMIN_H

#include "user.h"

#include <memory>
#include <mutex>
#include <string>
#include <vector>

class Admin : public User
{
  public:
    Admin() = delete;
    Admin(std::string username, std::string fullName, std::string email);
    bool createUser(std::string username,
                    std::string password,
                    bool isAdmin,
                    std::string fullName,
                    std::string email);
    bool deleteUser(std::string username);
};

#endif /* ADMIN_H */
