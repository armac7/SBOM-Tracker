/*
 * Name: Kenya Lopez
 * Date: 12/03/2025
 * File: Session.cpp
 * Description:
 *   Stores and manages session data for the currently authenticated user,
 *   including username and access role. This module enables views across
 *   the application to identify the active user and enforce authorization
 *   rules when loading or modifying project data.
 */

#include "Session.h"

SessionData session;

