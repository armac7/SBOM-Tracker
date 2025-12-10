/*
 * Name: Kenya Lopez
 * Date: 12/03/2025
 * File: Session.h
 * Description:
 *   Declares the SessionData structure used to store session-level information
 *   about the currently authenticated user, including username and role.
 *   This information is shared across views to enforce authentication and
 *   authorization policies throughout the SBOM system.
 */

#ifndef SESSION_H
#define SESSION_H

#include <string>

struct SessionData
{
  std::string username;
  int role { 0 };
};

extern SessionData session;

#endif

