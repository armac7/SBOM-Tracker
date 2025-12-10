/*
 * Name: Kenya Lopez
 * Date: 12/03/2025
 * File: LoginView.cpp
 * Description:
 *   Implements the login interface for the SBOM Tracking System.
 *   Handles credential input, user authentication, and transitions to
 *   the ProjectDashboardView upon successful authentication. Provides
 *   validation feedback for invalid login attempts.
 */

#include "LoginView.h"
#include "ProjectDashboardView.h"
#include "Session.h"

#include <Wt/WApplication.h>
#include <Wt/WContainerWidget.h>
#include <Wt/WLineEdit.h>
#include <Wt/WPasswordEdit.h>
#include <Wt/WPushButton.h>
#include <Wt/WText.h>

#include "../model/Authentication.h"

extern SessionData session;

LoginView::LoginView()
{
  buildUI();
}

void
LoginView::buildUI()
{
  auto container = addWidget(std::make_unique<Wt::WContainerWidget>());
  container->addStyleClass("card-container");

  container->addWidget(
    std::make_unique<Wt::WText>("<h3>SBOM Management System</h3>"));

  // Username input
  container->addWidget(std::make_unique<Wt::WText>("Username:"));
  usernameEdit = container->addWidget(std::make_unique<Wt::WLineEdit>());

  // Password input
  container->addWidget(std::make_unique<Wt::WText>("Password:"));
  passwordEdit = container->addWidget(std::make_unique<Wt::WPasswordEdit>());

  // Feedback area
  feedback = container->addWidget(std::make_unique<Wt::WText>(""));

  // Login button
  auto loginBtn =
    container->addWidget(std::make_unique<Wt::WPushButton>("Login"));

  loginBtn->clicked().connect([=] {
    std::string user = usernameEdit->text().toUTF8();
    std::string pass = passwordEdit->text().toUTF8();

    Authentication auth;

    if (!auth.authenticateUser(user, pass)) {
      feedback->setText("<p style='color:red;'>Invalid credentials.</p>");
      return;
    }

    session.username = user;
    session.role = auth.getRole();

    auto app = Wt::WApplication::instance();
    app->root()->clear();
    app->root()->addWidget(
      std::make_unique<ProjectDashboardView>(session.role));
  });
}

