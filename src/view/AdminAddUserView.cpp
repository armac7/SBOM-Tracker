/*
 * AdminAddUserView.cpp
 *
 * Implements the AdminAddUserView class. This UI allows an administrator to
 * input new user details such as username, password, full name, and email.
 * This version performs basic validation and displays placeholder feedback.
 *
 */

#include "AdminAddUserView.h"
#include "ProjectDashboardView.h"

#include <Wt/WApplication.h>
#include <Wt/WBreak.h>
#include <Wt/WLineEdit.h>
#include <Wt/WPasswordEdit.h>
#include <Wt/WPushButton.h>
#include <Wt/WText.h>

using namespace Wt;

AdminAddUserView::AdminAddUserView()
{
  buildUI();
}

void
AdminAddUserView::buildUI()
{
  addWidget(std::make_unique<WText>("<h2>Add New User</h2>"));
  addWidget(std::make_unique<WBreak>());

  addWidget(std::make_unique<WText>("Username: "));
  usernameEdit = addWidget(std::make_unique<WLineEdit>());
  usernameEdit->setMargin(5);
  addWidget(std::make_unique<WBreak>());

  addWidget(std::make_unique<WText>("Password: "));
  passwordEdit = addWidget(std::make_unique<WPasswordEdit>());
  passwordEdit->setMargin(5);
  addWidget(std::make_unique<WBreak>());

  addWidget(std::make_unique<WText>("Full Name: "));
  fullNameEdit = addWidget(std::make_unique<WLineEdit>());
  fullNameEdit->setMargin(5);
  addWidget(std::make_unique<WBreak>());

  addWidget(std::make_unique<WText>("Email: "));
  emailEdit = addWidget(std::make_unique<WLineEdit>());
  emailEdit->setMargin(5);
  addWidget(std::make_unique<WBreak>());

  feedback = addWidget(std::make_unique<WText>(""));
  addWidget(std::make_unique<WBreak>());

  auto saveBtn = addWidget(std::make_unique<WPushButton>("Save User"));
  saveBtn->setStyleClass("btn btn-primary btn-sm");

  saveBtn->clicked().connect([=] {
    if (usernameEdit->text().empty() ||
        passwordEdit->text().empty() ||
        fullNameEdit->text().empty() ||
        emailEdit->text().empty()) {
      feedback->setText("<span style='color:red;'>All fields are required."
                        "</span>");
      return;
    }

    feedback->setText("<span style='color:green;'>User saved (placeholder)."
                      "</span>");
  });

  auto cancelBtn = addWidget(std::make_unique<WPushButton>("Cancel"));
  cancelBtn->setStyleClass("btn btn-secondary btn-sm");
  cancelBtn->setMargin(5);

  cancelBtn->clicked().connect([] {
    auto app = WApplication::instance();
    app->root()->clear();
    app->root()->addWidget(
      std::make_unique<ProjectDashboardView>(1));
  });
}

