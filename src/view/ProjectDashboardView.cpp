/*
 * Name: Kenya Lopez
 * Date: 12/03/2025
 * File: ProjectDashboardView.cpp
 * Description:
 *   Implements the ProjectDashboardView class, which serves as the main user
 *   dashboard. Displays all projects accessible to the current user, provides
 *   navigation for SBOM management, and exposes administrative controls for
 *   admin accounts. Users may view, edit, or delete projects, and admins may
 *   view logs or manage user accounts.
 */
#include "ProjectDashboardView.h"
#include "AddProjectView.h"
#include "AdminLogView.h"
#include "AdminUserView.h"
#include "LoginView.h"
#include "SBOMEntryListView.h"
#include "Session.h"

#include <Wt/WApplication.h>
#include <Wt/WBreak.h>
#include <Wt/WLineEdit.h>
#include <Wt/WPushButton.h>
#include <Wt/WTable.h>
#include <Wt/WText.h>

#include "../model/log.h"
#include "../model/user.h"

#include <fstream>
#include <sstream>
#include <unordered_map>

extern SessionData session;

using namespace Wt;

struct ProjectRow
{
  std::string userID;
  std::string projectID;
  std::string projectName;
  std::string description;
  std::string ownerName;
  std::string ownerEmail;
};

std::vector<ProjectRow>
loadProjectsForDashboard(int role)
{
  std::vector<ProjectRow> rows;

  
  std::unordered_map<std::string, std::pair<std::string, std::string>> userInfo;
  {
    std::ifstream file("users.txt");
    std::string line;

    while (std::getline(file, line)) {
      std::stringstream ss(line);
      std::string user, pass, roleStr, full, email;

      std::getline(ss, user, ',');
      std::getline(ss, pass, ',');
      std::getline(ss, roleStr, ',');
      std::getline(ss, full, ',');
      std::getline(ss, email, ',');

      userInfo[user] = { full, email };
    }
  }

  
  {
    std::ifstream file("projects.txt");
    std::string line;

    while (std::getline(file, line)) {
      std::stringstream ss(line);
      std::string uid, pid, name, desc;

      std::getline(ss, uid, ',');
      std::getline(ss, pid, ',');
      std::getline(ss, name, ',');
      std::getline(ss, desc, ',');

      
      if (role == 0 && uid != session.username)
        continue;

      ProjectRow r;
      r.userID = uid;
      r.projectID = pid;
      r.projectName = name;
      r.description = desc;
      r.ownerName = userInfo[uid].first;
      r.ownerEmail = userInfo[uid].second;

      rows.push_back(r);
    }
  }

  return rows;
}

ProjectDashboardView::ProjectDashboardView(int role)
  : role_(role)
{
  buildUI();
}

void
ProjectDashboardView::buildUI()
{
  addWidget(std::make_unique<WText>("<h2>Project Dashboard</h2>"));
  addWidget(std::make_unique<WBreak>());

  
  if (role_ == 1) {
    auto btnUsers = addWidget(std::make_unique<WPushButton>("Admin: Users"));
    btnUsers->setMargin(5);
    btnUsers->clicked().connect([] {
      auto app = WApplication::instance();
      app->root()->clear();
      app->root()->addWidget(std::make_unique<AdminUserView>());
    });

    auto btnLogs = addWidget(std::make_unique<WPushButton>("Admin: Logs"));
    btnLogs->setMargin(5);
    btnLogs->clicked().connect([] {
      auto app = WApplication::instance();
      app->root()->clear();
      app->root()->addWidget(std::make_unique<AdminLogView>());
    });

    addWidget(std::make_unique<WBreak>());
  }

  
  auto logoutBtn = addWidget(std::make_unique<WPushButton>("Logout"));
  logoutBtn->setMargin(5);
  logoutBtn->clicked().connect([] {
    auto app = WApplication::instance();
    app->root()->clear();
    app->root()->addWidget(std::make_unique<LoginView>());
  });

  addWidget(std::make_unique<WBreak>());

  
  auto addBtn = addWidget(std::make_unique<WPushButton>("Add Project"));
  addBtn->setMargin(5);
  addBtn->clicked().connect([=] {
    auto app = WApplication::instance();
    app->root()->clear();
    app->root()->addWidget(std::make_unique<AddProjectView>(role_));
  });

  addWidget(std::make_unique<WBreak>());
  addWidget(std::make_unique<WText>("<h3>Projects</h3>"));
  addWidget(std::make_unique<WBreak>());

  
  projectTable = addWidget(std::make_unique<WTable>());
  projectTable->setHeaderCount(6);

  projectTable->elementAt(0, 0)->addWidget(
    std::make_unique<WText>("Project ID"));
  projectTable->elementAt(0, 1)->addWidget(std::make_unique<WText>("Title"));
  projectTable->elementAt(0, 2)->addWidget(
    std::make_unique<WText>("Owner Name"));
  projectTable->elementAt(0, 3)->addWidget(
    std::make_unique<WText>("Owner Email"));
  projectTable->elementAt(0, 4)->addWidget(
    std::make_unique<WText>("Description"));
  projectTable->elementAt(0, 5)->addWidget(std::make_unique<WText>("Actions"));

  
  for (int col = 0; col < 6; col++) {
    projectTable->elementAt(0, col)->decorationStyle().setBackgroundColor(
      Wt::WColor("#3F65FF"));
    projectTable->elementAt(0, col)->decorationStyle().setForegroundColor(
      Wt::WColor("#FFFFFF"));
    projectTable->elementAt(0, col)->decorationStyle().font().setWeight(
      Wt::WFont::Weight::Bold);
  }

  auto rows = loadProjectsForDashboard(role_);

  
  std::sort(rows.begin(), rows.end(), [](const auto& a, const auto& b) {
    return a.projectID < b.projectID;
  });

  int row = 1;

  for (auto& p : rows) {

    std::string pid = p.projectID;

    projectTable->elementAt(row, 0)->addWidget(
      std::make_unique<WText>(p.projectID));
    projectTable->elementAt(row, 1)->addWidget(
      std::make_unique<WText>(p.projectName));
    projectTable->elementAt(row, 2)->addWidget(
      std::make_unique<WText>(p.ownerName));
    projectTable->elementAt(row, 3)->addWidget(
      std::make_unique<WText>(p.ownerEmail));
    projectTable->elementAt(row, 4)->addWidget(
      std::make_unique<WText>(p.description));

    
    auto viewBtn = projectTable->elementAt(row, 5)->addWidget(
      std::make_unique<WPushButton>("View"));
    viewBtn->setMargin(2);
    viewBtn->clicked().connect([pid] {
      auto app = WApplication::instance();
      app->root()->clear();
      app->root()->addWidget(
        std::make_unique<SBOMEntryListView>(false, session.role, pid));
    });

    
    auto editBtn = projectTable->elementAt(row, 5)->addWidget(
      std::make_unique<WPushButton>("Edit"));
    editBtn->setMargin(2);
    editBtn->clicked().connect([pid] {
      auto app = WApplication::instance();
      app->root()->clear();
      app->root()->addWidget(
        std::make_unique<SBOMEntryListView>(true, session.role, pid));
    });

    
    auto deleteBtn = projectTable->elementAt(row, 5)->addWidget(
      std::make_unique<WPushButton>("Delete"));
    deleteBtn->setStyleClass("btn btn-danger btn-sm");
    deleteBtn->setMargin(2);

    deleteBtn->clicked().connect([pid = p.projectID] {
      
      {
        std::ifstream in("projects.txt");
        std::ofstream out("projects_temp.txt");
        std::string line;

        while (std::getline(in, line)) {
          std::stringstream ss(line);
          std::string uid, projectID;
          std::getline(ss, uid, ',');
          std::getline(ss, projectID, ',');

          if (projectID != pid) {
            out << line << "\n";
          }
        }

        in.close();
        out.close();
        std::remove("projects.txt");
        std::rename("projects_temp.txt", "projects.txt");
      }

      
      {
        std::ifstream in("sboms.txt");
        std::ofstream out("sboms_temp.txt");
        std::string line;

        while (std::getline(in, line)) {
          std::stringstream ss(line);
          std::string sbID, prID;
          std::getline(ss, sbID, ',');
          std::getline(ss, prID, ',');

          if (prID != pid) {
            out << line << "\n";
          }
        }

        in.close();
        out.close();
        std::remove("sboms.txt");
        std::rename("sboms_temp.txt", "sboms.txt");
      }

      
      auto app = WApplication::instance();
      app->root()->clear();
      app->root()->addWidget(
        std::make_unique<ProjectDashboardView>(session.role));
    });

    
    for (int col = 0; col < 6; col++) {
      projectTable->elementAt(row, col)->decorationStyle().setBackgroundColor(
        Wt::WColor("#FFFFFF"));
      projectTable->elementAt(row, col)->decorationStyle().setForegroundColor(
        Wt::WColor("#000000"));
    }

    row++;
  }
}

