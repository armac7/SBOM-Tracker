/*
 * Name: Kenya Lopez
 * Date: 12/03/2025
 * File: LoginView.h
 * Description:
 *   Declares the LoginView class, which provides the user authentication
 *   interface for the SBOM Tracking System. The class defines UI elements
 *   for entering credentials and methods supporting login validation and
 *   transitions to the ProjectDashboardView.
 */

#ifndef LOGINVIEW_H
#define LOGINVIEW_H

#include <Wt/WContainerWidget.h>
#include <Wt/WLineEdit.h>
#include <Wt/WPasswordEdit.h>
#include <Wt/WText.h>

class LoginView : public Wt::WContainerWidget
{
public:
  LoginView();

private:
  void buildUI();

  Wt::WLineEdit* usernameEdit { nullptr };
  Wt::WPasswordEdit* passwordEdit { nullptr };
  Wt::WText* feedback { nullptr };
};

#endif

