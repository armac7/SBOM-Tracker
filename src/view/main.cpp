/*
 * Name: Kenya Lopez
 * Date: 12/03/2025
 * File: main.cpp
 * Description:
 *   Entry point of the SBOM Management System. Initializes the Wt
 *   application, loads global stylesheets, and launches the LoginView
 *   as the initial interface. This file configures the Wt runtime
 *   environment for the web-based application.
 */

#include <Wt/WApplication.h>
#include <Wt/WContainerWidget.h>
#include <Wt/WEnvironment.h>

#include "LoginView.h"
#include "user.h"

class SBOMApplication : public Wt::WApplication
{
public:
  explicit SBOMApplication(const Wt::WEnvironment& env)
    : Wt::WApplication(env)
  {
    setTitle("SBOM Management System");

    // Load CSS stylesheet
    useStyleSheet("/style.css");

    // Begin application at login screen
    root()->addWidget(std::make_unique<LoginView>());
  }

  void setCurrentUser(std::shared_ptr<User> u)
  {
    currentUser = u;
  }

  std::shared_ptr<User> getCurrentUser()
  {
    return currentUser;
  }

private:
  std::shared_ptr<User> currentUser;
};

std::unique_ptr<Wt::WApplication>
createApplication(const Wt::WEnvironment& env)
{
  return std::make_unique<SBOMApplication>(env);
}

int
main(int argc, char** argv)
{
  return Wt::WRun(argc, argv, &createApplication);
}

