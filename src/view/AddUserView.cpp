/*
 * AddUserView.cpp
 *
 * Implements the AddUserView class, which provides a form-based UI for
 * administrators to add new users to the SBOM Management System. The form
 * validates input fields, enforces password rules, and creates the user via
 * the Admin model's createUser() method.
 *
 */

#include "AddUserView.h"
#include "../model/admin.h"
#include "../model/user.h"
#include "AdminUserView.h"
#include "ProjectDashboardView.h"

#include <Wt/WApplication.h>
#include <Wt/WBreak.h>
#include <Wt/WCheckBox.h>
#include <Wt/WLineEdit.h>
#include <Wt/WPushButton.h>
#include <Wt/WText.h>

#include <cctype>

using namespace Wt;

AddUserView::AddUserView(Admin* admin)
  : admin_(admin)
{
  buildUI();
}

void
AddUserView::buildUI()
{
  addWidget(std::make_unique<WText>("<h2>Add User</h2>"));
  addWidget(std::make_unique<WBreak>());

  addWidget(std::make_unique<WText>("User Name: "));
  userNameEdit = addWidget(std::make_unique<WLineEdit>());
  userNameEdit->setMargin(5);
  addWidget(std::make_unique<WBreak>());

  addWidget(std::make_unique<WText>("Email: "));
  userEmailEdit = addWidget(std::make_unique<WLineEdit>());
  userEmailEdit->setMargin(5);
  addWidget(std::make_unique<WBreak>());

  addWidget(std::make_unique<WText>("Full Name: "));
  fullNameEdit = addWidget(std::make_unique<WLineEdit>());
  fullNameEdit->setMargin(5);
  addWidget(std::make_unique<WBreak>());

  addWidget(std::make_unique<WText>("Password: "));
  passwordEdit = addWidget(std::make_unique<WLineEdit>());
  passwordEdit->setMargin(5);
  addWidget(std::make_unique<WBreak>());

  adminCheckBox = addWidget(std::make_unique<WCheckBox>("Admin"));
  adminCheckBox->setMargin(5);
  addWidget(std::make_unique<WBreak>());

  feedback = addWidget(std::make_unique<WText>());
  addWidget(std::make_unique<WBreak>());

  auto saveBtn = addWidget(std::make_unique<WPushButton>("Save"));
  saveBtn->setStyleClass("btn btn-primary btn-sm");
  saveBtn->setMargin(5);

  saveBtn->clicked().connect([this] {
    feedback->setText("");

    std::string username = userNameEdit->text().toUTF8();
    std::string email = userEmailEdit->text().toUTF8();
    std::string fullName = fullNameEdit->text().toUTF8();
    std::string password = passwordEdit->text().toUTF8();

    if (username.empty() || email.empty() || fullName.empty() ||
        password.empty()) {
      feedback->setText("<span style='color:red;'>All fields are required."
                        "</span>");
      return;
    }

    if (password.length() < 6 || password.length() > 12 ||
        password == username) {
      feedback->setText("<span style='color:red;'>Invalid password format."
                        "</span>");
      return;
    }

    bool hasUpper = false;
    bool hasLower = false;
    bool hasDigit = false;
    bool hasSymbol = false;

    for (char c : password) {
      unsigned char uc = static_cast<unsigned char>(c);

      if (std::isupper(uc)) {
        hasUpper = true;
      } else if (std::islower(uc)) {
        hasLower = true;
      } else if (std::isdigit(uc)) {
        hasDigit = true;
      } else {
        hasSymbol = true;
      }
    }

    if (!(hasUpper && hasLower && hasDigit && hasSymbol)) {
      feedback->setText("<span style='color:red;'>Invalid password format."
                        "</span>");
      return;
    }

    bool isAdmin = adminCheckBox->isChecked();
    admin_->createUser(username, password, isAdmin, fullName, email);

    auto app = WApplication::instance();
    app->root()->clear();
    app->root()->addWidget(std::make_unique<AdminUserView>());
  });

  auto cancelBtn = addWidget(std::make_unique<WPushButton>("Cancel"));
  cancelBtn->setStyleClass("btn btn-secondary btn-sm");
  cancelBtn->setMargin(5);

  cancelBtn->clicked().connect([] {
    auto app = WApplication::instance();
    app->root()->clear();
    app->root()->addWidget(std::make_unique<AdminUserView>());
  });
}

