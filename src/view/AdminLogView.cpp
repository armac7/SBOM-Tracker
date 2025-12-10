/*
 * AdminLogView.cpp
 *
 * Implements the AdminLogView class, which allows administrators to view all
 * logged system activity. The view reads logs.txt, parses each entry, and
 * displays them in a WTable with formatted columns.
 *
 */

#include "AdminLogView.h"
#include "ProjectDashboardView.h"

#include <Wt/WApplication.h>
#include <Wt/WBreak.h>
#include <Wt/WPushButton.h>
#include <Wt/WTable.h>
#include <Wt/WText.h>

#include <fstream>
#include <sstream>
#include <vector>

using namespace Wt;

AdminLogView::AdminLogView()
{
  buildUI();
}

void
AdminLogView::buildUI()
{
  addWidget(std::make_unique<WText>("<h2>Activity Logs</h2>"));
  addWidget(std::make_unique<WBreak>());

  auto backButton =
    addWidget(std::make_unique<WPushButton>("Back to Dashboard"));
  backButton->setStyleClass("btn btn-secondary btn-sm");
  backButton->setMargin(5);

  backButton->clicked().connect([] {
    auto app = WApplication::instance();
    app->root()->clear();
    app->root()->addWidget(std::make_unique<ProjectDashboardView>(1));
  });

  addWidget(std::make_unique<WBreak>());

  auto table = addWidget(std::make_unique<WTable>());
  table->setHeaderCount(1);
  table->addStyleClass("table table-striped");

  // Header row
  table->elementAt(0, 0)->addWidget(std::make_unique<WText>("Log ID"));
  table->elementAt(0, 1)->addWidget(std::make_unique<WText>("User ID"));
  table->elementAt(0, 2)->addWidget(std::make_unique<WText>("Timestamp"));
  table->elementAt(0, 3)->addWidget(std::make_unique<WText>("Action"));
  table->elementAt(0, 4)->addWidget(std::make_unique<WText>("Affected Entry"));

  std::ifstream logFile("logs.txt");

  if (logFile.is_open()) {
    std::string line;
    int row = 1;

    while (std::getline(logFile, line)) {
      if (line.empty()) {
        continue;
      }

      std::stringstream ss(line);
      std::string logID;
      std::string userID;
      std::string timestamp;
      std::string actionType;
      std::string affectedEntry;

      std::getline(ss, logID, ',');
      std::getline(ss, userID, ',');
      std::getline(ss, timestamp, ',');
      std::getline(ss, actionType, ',');
      std::getline(ss, affectedEntry);

      table->elementAt(row, 0)->addWidget(std::make_unique<WText>(logID));
      table->elementAt(row, 1)->addWidget(std::make_unique<WText>(userID));
      table->elementAt(row, 2)->addWidget(std::make_unique<WText>(timestamp));
      table->elementAt(row, 3)->addWidget(std::make_unique<WText>(actionType));
      table->elementAt(row, 4)->addWidget(std::make_unique<WText>(affectedEntry));

      row++;
    }

    logFile.close();

    // Empty file case
    if (row == 1) {
      table->elementAt(1, 0)->setColumnSpan(5);
      table->elementAt(1, 0)->addWidget(
        std::make_unique<WText>("<em>No logs available</em>"));
    }
  } else {
    // Error reading file
    table->elementAt(1, 0)->setColumnSpan(5);
    table->elementAt(1, 0)->addWidget(
      std::make_unique<WText>(
        "<em style='color:red;'>Unable to read logs.txt file</em>"));
  }
}

