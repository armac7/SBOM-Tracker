/*
 * AdminUserView.cpp
 *
 * Implements the AdminUserView class. This view enables administrators
 * to view all registered users, create new users, and delete existing
 * users. A cascading delete operation removes the user, their projects,
 * and any SBOM components associated with those projects.
 *
 */

#include "AdminUserView.h"
#include "AddUserView.h"
#include "ProjectDashboardView.h"

#include <Wt/WApplication.h>
#include <Wt/WBreak.h>
#include <Wt/WPushButton.h>
#include <Wt/WTable.h>
#include <Wt/WText.h>

#include <fstream>
#include <sstream>
#include <vector>
#include <algorithm>
#include <cstdio>

using namespace Wt;

AdminUserView::AdminUserView()
{
  buildUI();
}

void
AdminUserView::buildUI()
{
  addWidget(std::make_unique<WText>("<h2>User Management</h2>"));
  addWidget(std::make_unique<WBreak>());

  auto backButton =
    addWidget(std::make_unique<WPushButton>("Back to Dashboard"));
  backButton->setStyleClass("btn btn-secondary btn-sm");
  backButton->setMargin(5);

  backButton->clicked().connect([] {
    auto app = WApplication::instance();
    app->root()->clear();
    app->root()->addWidget(
      std::make_unique<ProjectDashboardView>(1));
  });

  Admin* admin = new Admin("admin", "Admin", "admin@una.edu");

  auto usrButton = addWidget(std::make_unique<WPushButton>("Add User"));
  usrButton->setStyleClass("btn btn-primary btn-sm");
  usrButton->setMargin(5);

  usrButton->clicked().connect([admin] {
    auto app = WApplication::instance();
    app->root()->clear();
    app->root()->addWidget(std::make_unique<AddUserView>(admin));
  });

  addWidget(std::make_unique<WBreak>());

  auto table = addWidget(std::make_unique<WTable>());
  table->setHeaderCount(1);

  table->elementAt(0, 0)->addWidget(std::make_unique<WText>("Username"));
  table->elementAt(0, 1)->addWidget(std::make_unique<WText>("Email"));
  table->elementAt(0, 2)->addWidget(std::make_unique<WText>("Actions"));

  std::ifstream userFile("users.txt");
  std::string line;
  int count = 1;

  if (!userFile.is_open()) {
    addWidget(std::make_unique<WText>(
      "<h3>ERROR: Could not open users.txt</h3>"));
    return;
  }

  while (std::getline(userFile, line)) {
    std::stringstream ss(line);
    std::string segment;
    std::vector<std::string> rowData;

    while (std::getline(ss, segment, ',')) {
      rowData.push_back(segment);
    }

    if (rowData.size() < 5) {
      continue;
    }

    std::string userName = rowData[0];
    std::string email = rowData[4];

    table->elementAt(count, 0)->addWidget(
      std::make_unique<WText>(userName));
    table->elementAt(count, 1)->addWidget(
      std::make_unique<WText>(email));

    auto deleteBtn = table->elementAt(count, 2)->addWidget(
      std::make_unique<WPushButton>("Delete"));
    deleteBtn->setStyleClass("btn btn-primary btn-sm");

    deleteBtn->clicked().connect([userName]() {

      {
        std::ifstream in("users.txt");
        std::ofstream out("users_temp.txt");
        std::string line;

        while (std::getline(in, line)) {
          if (line.rfind(userName + ",", 0) != 0) {
            out << line << "\n";
          }
        }

        in.close();
        out.close();
        std::remove("users.txt");
        std::rename("users_temp.txt", "users.txt");
      }

      std::vector<std::string> deletedProjects;

      {
        std::ifstream in("projects.txt");
        std::ofstream out("projects_temp.txt");
        std::string line;

        while (std::getline(in, line)) {
          std::stringstream ss(line);
          std::string uid;
          std::string pid;

          std::getline(ss, uid, ',');
          std::getline(ss, pid, ',');

          if (uid == userName) {
            deletedProjects.push_back(pid);
            continue;
          }

          out << line << "\n";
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
          std::string sid;
          std::string pid;

          std::getline(ss, sid, ',');
          std::getline(ss, pid, ',');

          bool belongsToDeletedProject =
            std::find(deletedProjects.begin(),
                      deletedProjects.end(),
                      pid) != deletedProjects.end();

          if (!belongsToDeletedProject) {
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
        std::make_unique<AdminUserView>());
    });

    count++;
  }

  userFile.close();
}

