/*
 * AddSBOMView.cpp
 *
 * Implements the AddSBOMView class, which allows users to add or edit SBOM
 * components for a selected project. The view validates all required fields,
 * checks user permissions, writes changes through the User model, and logs
 * all create/edit actions.
 *
 */

#include "AddSBOMView.h"
#include "SBOMEntryListView.h"
#include "Session.h"

#include <Wt/WApplication.h>
#include <Wt/WBreak.h>
#include <Wt/WLineEdit.h>
#include <Wt/WPushButton.h>
#include <Wt/WText.h>
#include <Wt/WTextArea.h>

#include "../model/log.h"
#include "../model/user.h"

#include <ctime>
#include <fstream>
#include <sstream>
#include <string>

using namespace Wt;

extern SessionData session;

// Generates a unique SBOM ID based on project ID + timestamp + incrementing counter.
static std::string
generateSBOMID(const std::string& projectID)
{
  static int counter = 0;
  std::time_t now = std::time(nullptr);

  return projectID + "_" +
         std::to_string(now) + "_" +
         std::to_string(counter++);
}

// Reads the owning user ID for a project from projects.txt.
std::string
getProjectOwnerFromFile(const std::string& projectID)
{
  std::ifstream file("projects.txt");
  std::string line;

  while (std::getline(file, line)) {
    std::stringstream ss(line);
    std::string uid;
    std::string pid;

    std::getline(ss, uid, ',');
    std::getline(ss, pid, ',');

    if (pid == projectID) {
      return uid;
    }
  }

  return "";
}

AddSBOMView::AddSBOMView(const std::string& projectID)
  : projectID_(projectID)
  , editMode_(false)
{
  buildUI();
}

AddSBOMView::AddSBOMView(const std::string& projectID, const SBOM& existing)
  : projectID_(projectID)
  , editMode_(true)
  , existing_(existing)
{
  buildUI();
}

void
AddSBOMView::buildUI()
{
  if (editMode_) {
    addWidget(std::make_unique<WText>("<h2>Edit SBOM Component</h2>"));
  } else {
    addWidget(std::make_unique<WText>("<h2>Add SBOM Component</h2>"));
  }

  addWidget(std::make_unique<WBreak>());

  addWidget(std::make_unique<WText>("Component Name: "));
  nameEdit = addWidget(std::make_unique<WLineEdit>());
  nameEdit->setPlaceholderText("e.g., React");
  nameEdit->setMargin(5);
  addWidget(std::make_unique<WBreak>());

  addWidget(std::make_unique<WText>("Version: "));
  versionEdit = addWidget(std::make_unique<WLineEdit>());
  versionEdit->setPlaceholderText("e.g., 18.2.1");
  versionEdit->setMargin(5);
  addWidget(std::make_unique<WBreak>());

  addWidget(std::make_unique<WText>("License: "));
  licenseEdit = addWidget(std::make_unique<WLineEdit>());
  licenseEdit->setPlaceholderText("e.g., MIT");
  licenseEdit->setMargin(5);
  addWidget(std::make_unique<WBreak>());

  addWidget(std::make_unique<WText>("Source / Origin: "));
  originEdit = addWidget(std::make_unique<WLineEdit>());
  originEdit->setPlaceholderText("e.g., npm registry");
  originEdit->setMargin(5);
  addWidget(std::make_unique<WBreak>());

  addWidget(std::make_unique<WText>("Description: "));
  descEdit = addWidget(std::make_unique<WTextArea>());
  descEdit->setColumns(40);
  descEdit->setRows(3);
  descEdit->setMargin(5);
  addWidget(std::make_unique<WBreak>());

  if (editMode_) {
    nameEdit->setText(existing_.componentName);
    versionEdit->setText(existing_.versionNumber);
    licenseEdit->setText(existing_.licenseType);
    originEdit->setText(existing_.sourceOrigin);
    descEdit->setText(existing_.description);
  }

  feedback = addWidget(std::make_unique<WText>(""));
  addWidget(std::make_unique<WBreak>());

  auto saveBtn = addWidget(
    std::make_unique<WPushButton>(editMode_ ? "Save Changes" :
                                             "Save Component"));
  saveBtn->setStyleClass("btn btn-success btn-sm");
  saveBtn->setMargin(5);

  saveBtn->clicked().connect([this] {
    feedback->setText("");

    if (nameEdit->text().empty() ||
        versionEdit->text().empty() ||
        licenseEdit->text().empty() ||
        originEdit->text().empty() ||
        descEdit->text().empty()) {
      feedback->setText("<span style='color:red;'>All fields are required."
                        "</span>");
      return;
    }

    std::string name = nameEdit->text().toUTF8();
    std::string version = versionEdit->text().toUTF8();
    std::string license = licenseEdit->text().toUTF8();
    std::string origin = originEdit->text().toUTF8();
    std::string desc = descEdit->text().toUTF8();

    std::string projectOwnerID = getProjectOwnerFromFile(projectID_);

    if (session.username != projectOwnerID && session.role != 1) {
      feedback->setText("<span style='color:red;'>Permission denied. You can "
                        "only edit your own projects.</span>");
      return;
    }

    User u(projectOwnerID, false, "", "");
    bool ok = false;

    if (editMode_) {
      ok = u.editSBOM(projectID_,
                      existing_.sbomID,
                      name,
                      version,
                      license,
                      origin,
                      desc);

      if (ok) {
        eventLog log(session.username, "Edit", existing_.sbomID);
        log.recordLogs();
      }
    } else {
      std::string newID = generateSBOMID(projectID_);
      ok = u.addSBOM(projectID_,
                     newID,
                     name,
                     version,
                     license,
                     origin,
                     desc);

      if (ok) {
        eventLog log(session.username, "Create", newID);
        log.recordLogs();
      }
    }

    if (!ok) {
      feedback->setText("<span style='color:red;'>Unable to save component. "
                        "Please check data and try again.</span>");
      return;
    }

    auto app = WApplication::instance();
    app->root()->clear();
    app->root()->addWidget(
      std::make_unique<SBOMEntryListView>(true,
                                          session.role,
                                          projectID_));
  });

  auto cancelBtn = addWidget(std::make_unique<WPushButton>("Cancel"));
  cancelBtn->setStyleClass("btn btn-secondary btn-sm");
  cancelBtn->setMargin(5);

  cancelBtn->clicked().connect([pid = projectID_] {
    auto app = WApplication::instance();
    app->root()->clear();
    app->root()->addWidget(
      std::make_unique<SBOMEntryListView>(true,
                                          session.role,
                                          pid));
  });
}

