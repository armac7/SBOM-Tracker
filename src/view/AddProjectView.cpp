/*
 * AddProjectView.cpp
 *
 * Implements the AddProjectView class, which provides a UI form to create a
 * new SBOM project. The user enters a project ID, title, and description.
 * Input is validated and then passed to the User model for creation. If
 * successful, the user is redirected to the ProjectDashboardView. All actions
 * are logged to the system event log.
 *
 */

#include "AddProjectView.h"
#include "ProjectDashboardView.h"
#include "Session.h"

#include <Wt/WApplication.h>
#include <Wt/WBreak.h>
#include <Wt/WLineEdit.h>
#include <Wt/WPushButton.h>
#include <Wt/WText.h>

#include "../model/log.h"
#include "../model/user.h"

extern SessionData session;

using namespace Wt;

AddProjectView::AddProjectView(int role)
  : role_(role)
{
  buildUI();
}

void
AddProjectView::buildUI()
{
  addWidget(std::make_unique<WText>("<h2>Add SBOM Project</h2>"));
  addWidget(std::make_unique<WBreak>());

  addWidget(std::make_unique<WText>("Project ID: "));
  projectIDEdit = addWidget(std::make_unique<WLineEdit>());
  projectIDEdit->setMargin(5);
  addWidget(std::make_unique<WBreak>());

  addWidget(std::make_unique<WText>("Project Title: "));
  titleEdit = addWidget(std::make_unique<WLineEdit>());
  titleEdit->setMargin(5);
  addWidget(std::make_unique<WBreak>());

  addWidget(std::make_unique<WText>("Description: "));
  descEdit = addWidget(std::make_unique<WLineEdit>());
  descEdit->setMargin(5);
  addWidget(std::make_unique<WBreak>());

  feedback = addWidget(std::make_unique<WText>(""));
  addWidget(std::make_unique<WBreak>());

  auto saveBtn = addWidget(std::make_unique<WPushButton>("Save"));
  saveBtn->setStyleClass("btn btn-primary btn-sm");
  saveBtn->setMargin(5);

  auto cancelBtn = addWidget(std::make_unique<WPushButton>("Cancel"));
  cancelBtn->setStyleClass("btn btn-secondary btn-sm");
  cancelBtn->setMargin(5);

  saveBtn->clicked().connect([this] {
    feedback->setText("");

    if (projectIDEdit->text().empty() ||
        titleEdit->text().empty() ||
        descEdit->text().empty()) {
      feedback->setText("<span style='color:red;'>Project ID, Title, and "
                        "Description are required.</span>");
      return;
    }

    User u(session.username, session.role == 1, "", "");

    bool ok = u.createProject(projectIDEdit->text().toUTF8(),
                              titleEdit->text().toUTF8(),
                              descEdit->text().toUTF8());

    if (!ok) {
      feedback->setText("<span style='color:red;'>Project ID or Title already "
                        "exists.</span>");
      return;
    }

    eventLog log(session.username, "Create",
                 projectIDEdit->text().toUTF8());
    log.recordLogs();

    auto app = WApplication::instance();
    app->root()->clear();
    app->root()->addWidget(
      std::make_unique<ProjectDashboardView>(role_));
  });

  cancelBtn->clicked().connect([=] {
    auto app = WApplication::instance();
    app->root()->clear();
    app->root()->addWidget(
      std::make_unique<ProjectDashboardView>(session.role));
  });
}

