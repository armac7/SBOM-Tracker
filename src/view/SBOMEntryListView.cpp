/*
 * File: SBOMEntryListView.cpp
 * Description:
 *   Implements the SBOMEntryListView class. Displays SBOM components for a
 *   project, allows searching, editing, deleting, and exporting SBOM entries.
 *   Behavior depends on user role and edit/view mode.
 */

#include "SBOMEntryListView.h"
#include "AddSBOMView.h"
#include "ProjectDashboardView.h"
#include "Session.h"

#include <Wt/WApplication.h>
#include <Wt/WBreak.h>
#include <Wt/WLineEdit.h>
#include <Wt/WPushButton.h>
#include <Wt/WTable.h>
#include <Wt/WText.h>

#include "../model/SBOM.h"
#include "../model/log.h"
#include "../model/user.h"

#include <fstream>
#include <sstream>
#include <algorithm>

extern SessionData session;

using namespace Wt;

// Convert string to lowercase (used for search)
static std::string
toLower(const std::string& s)
{
  std::string out = s;
  std::transform(out.begin(), out.end(), out.begin(),
                 [](unsigned char c) { return std::tolower(c); });
  return out;
}

// Load SBOM entries for this project
static std::vector<SBOM>
loadSBOM(const std::string& projectID)
{
  std::vector<SBOM> rows;
  std::ifstream file("sboms.txt");
  std::string line;

  while (std::getline(file, line)) {
    if (line.empty()) {
      continue;
    }

    SBOM s = SBOM::unFormat(line);
    if (s.projectID == projectID) {
      rows.push_back(s);
    }
  }

  return rows;
}

SBOMEntryListView::SBOMEntryListView(bool editMode,
                                     int role,
                                     const std::string& projectID)
  : editMode_(editMode)
  , role_(role)
  , projectID_(projectID)
{
  buildUI(editMode);
}

void
SBOMEntryListView::buildUI(bool editMode)
{
  addWidget(std::make_unique<WText>(
    editMode ? "<h2>SBOM Edit</h2>" : "<h2>SBOM View</h2>"));
  addWidget(std::make_unique<WBreak>());

  // Load all SBOM rows
  auto allRows = loadSBOM(projectID_);

  // Search bar
  auto search = addWidget(std::make_unique<WLineEdit>());
  search->setPlaceholderText("Search by name or version");
  search->setMargin(5);

  auto searchBtn = addWidget(std::make_unique<WPushButton>("Search"));
  searchBtn->setStyleClass("btn btn-primary btn-sm");
  searchBtn->setMargin(5);

  addWidget(std::make_unique<WBreak>());

  // Add component (edit mode only)
  if (editMode) {
    auto addBtn = addWidget(std::make_unique<WPushButton>("+ Add Component"));
    addBtn->setStyleClass("btn btn-success btn-sm");
    addBtn->setMargin(5);

    addBtn->clicked().connect([pid = projectID_] {
      auto app = WApplication::instance();
      app->root()->clear();
      app->root()->addWidget(std::make_unique<AddSBOMView>(pid));
    });
  }

  // Export CSV
  auto exportBtn = addWidget(std::make_unique<WPushButton>("Export CSV"));
  exportBtn->setStyleClass("btn btn-primary btn-sm");
  exportBtn->setMargin(5);

  exportBtn->clicked().connect([pid = projectID_] {
    std::ifstream file("sboms.txt");
    std::ofstream out("sbom_export_" + pid + ".csv");

    out << "Component,Version,License,Origin,Description\n";

    std::string line;
    while (std::getline(file, line)) {
      if (line.empty()) {
        continue;
      }

      SBOM s = SBOM::unFormat(line);
      if (s.projectID == pid) {
        out << s.componentName << ","
            << s.versionNumber << ","
            << s.licenseType << ","
            << s.sourceOrigin << ","
            << s.description << "\n";
      }
    }
    out.close();
  });

  // Back button
  auto backBtn = addWidget(std::make_unique<WPushButton>("<- Back to Projects"));
  backBtn->setStyleClass("btn btn-secondary btn-sm");
  backBtn->setMargin(5);

  backBtn->clicked().connect([] {
    auto app = WApplication::instance();
    app->root()->clear();
    app->root()->addWidget(
      std::make_unique<ProjectDashboardView>(session.role));
  });

  addWidget(std::make_unique<WBreak>());
  addWidget(std::make_unique<WBreak>());

  // Table container
  WTable* table = addWidget(std::make_unique<WTable>());
  table->setHeaderCount(1);

  // Inner lambda to rebuild table (used for searching)
  auto buildTable = [=](const std::vector<SBOM>& rows) {
    table->clear();

    table->elementAt(0, 0)->addWidget(std::make_unique<WText>("Name"));
    table->elementAt(0, 1)->addWidget(std::make_unique<WText>("Version"));
    table->elementAt(0, 2)->addWidget(std::make_unique<WText>("License"));
    table->elementAt(0, 3)->addWidget(std::make_unique<WText>("Source/Origin"));
    table->elementAt(0, 4)->addWidget(std::make_unique<WText>("Description"));

    if (editMode) {
      table->elementAt(0, 5)->addWidget(std::make_unique<WText>("Actions"));
    }

    int r = 1;

    for (const auto& sb : rows) {
      table->elementAt(r, 0)->addWidget(
        std::make_unique<WText>(sb.componentName));
      table->elementAt(r, 1)->addWidget(
        std::make_unique<WText>(sb.versionNumber));
      table->elementAt(r, 2)->addWidget(
        std::make_unique<WText>(sb.licenseType));
      table->elementAt(r, 3)->addWidget(
        std::make_unique<WText>(sb.sourceOrigin));
      table->elementAt(r, 4)->addWidget(
        std::make_unique<WText>(sb.description));

      if (editMode) {
        // Edit button
        auto editBtn = table->elementAt(r, 5)->addWidget(
          std::make_unique<WPushButton>("Edit"));
        editBtn->setStyleClass("btn btn-warning btn-sm");
        editBtn->setMargin(3);

        editBtn->clicked().connect([pid = projectID_, sbCopy = sb] {
          auto app = WApplication::instance();
          app->root()->clear();
          app->root()->addWidget(
            std::make_unique<AddSBOMView>(pid, sbCopy));
        });

        // Delete button
        auto deleteBtn = table->elementAt(r, 6)->addWidget(
          std::make_unique<WPushButton>("Delete"));
        deleteBtn->setStyleClass("btn btn-danger btn-sm");
        deleteBtn->setMargin(3);

        deleteBtn->clicked().connect([pid = projectID_, sbid = sb.sbomID] {
          User u(session.username, session.role == 1, "", "");
          u.deleteSBOM(pid, sbid);

          auto app = WApplication::instance();
          app->root()->clear();
          app->root()->addWidget(
            std::make_unique<SBOMEntryListView>(true, session.role, pid));
        });
      }

      r++;
    }
  };

  // Initial table build
  buildTable(allRows);

  // Searching
  searchBtn->clicked().connect([=] {
    std::string q = toLower(search->text().toUTF8());
    std::vector<SBOM> filtered;

    for (const auto& sb : allRows) {
      std::string name = toLower(sb.componentName);
      std::string version = toLower(sb.versionNumber);

      if (name.find(q) != std::string::npos ||
          version.find(q) != std::string::npos) {
        filtered.push_back(sb);
      }
    }

    buildTable(filtered);
  });
}

