/*
 * GUI Tests for ProjectDashboardView
 */

#include <Wt/Test/WTestEnvironment.h>
#include <Wt/WApplication.h>
#include <Wt/WBreak.h>
#include <Wt/WCheckBox.h>
#include <Wt/WLineEdit.h>
#include <Wt/WPushButton.h>
#include <Wt/WTable.h>
#include <Wt/WText.h>
#include <gtest/gtest.h>

#include "../../src/view/ProjectDashboardView.h"
#include "../../src/view/Session.h"

extern SessionData session;

using namespace Wt;

// Helper function to count widgets
template<typename T>
int
countWidgetType(WContainerWidget* container)
{
  int count = 0;
  for (int i = 0; i < container->count(); ++i) {
    if (dynamic_cast<T*>(container->widget(i))) {
      count++;
    }
  }
  return count;
}

// Test that ProjectDashboardView can be created with admin role
TEST(ProjectDashboardViewBasic, ViewCreatesAdmin)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "admin";
  session.role = 1;

  auto view = std::make_unique<ProjectDashboardView>(1);

  ASSERT_NE(view, nullptr)
    << "ProjectDashboardView should be created for admin";

  session.username = "";
  session.role = 0;
}

// Test that ProjectDashboardView can be created with user role
TEST(ProjectDashboardViewBasic, ViewCreatesUser)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "user";
  session.role = 0;

  auto view = std::make_unique<ProjectDashboardView>(0);

  ASSERT_NE(view, nullptr)
    << "ProjectDashboardView should be created for regular user";

  session.username = "";
  session.role = 0;
}

// Test that view has children
TEST(ProjectDashboardViewBasic, ViewHasChildren)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "user";
  session.role = 0;

  auto view = std::make_unique<ProjectDashboardView>(0);

  // The view should have multiple widgets
  EXPECT_GT(view->count(), 0) << "View should contain widgets";

  session.username = "";
  session.role = 0;
}

// Test that admin view has admin buttons
TEST(ProjectDashboardViewAdmin, HasAdminButtons)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "admin";
  session.role = 1;

  auto view = std::make_unique<ProjectDashboardView>(1);

  int buttonCount = countWidgetType<WPushButton>(view.get());
  // Admin should have: Admin Users, Admin Logs, Logout, Add Project buttons (at
  // least 4)
  EXPECT_GE(buttonCount, 4) << "Admin view should have at least 4 buttons";

  session.username = "";
  session.role = 0;
}

// Test that user view has fewer buttons (no admin buttons)
TEST(ProjectDashboardViewUser, HasUserButtons)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "user";
  session.role = 0;

  auto view = std::make_unique<ProjectDashboardView>(0);

  int buttonCount = countWidgetType<WPushButton>(view.get());
  // Regular user should have: Logout, Add Project buttons (at least 2)
  EXPECT_GE(buttonCount, 2) << "User view should have at least 2 buttons";

  session.username = "";
  session.role = 0;
}

// Test for project table
TEST(ProjectDashboardViewGUI, HasProjectTable)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "user";
  session.role = 0;

  auto view = std::make_unique<ProjectDashboardView>(0);

  int tableCount = countWidgetType<WTable>(view.get());
  EXPECT_EQ(tableCount, 1) << "Should have 1 table for projects";

  session.username = "";
  session.role = 0;
}

// Test text labels
TEST(ProjectDashboardViewGUI, HasTextLabels)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "user";
  session.role = 0;

  auto view = std::make_unique<ProjectDashboardView>(0);

  int textCount = countWidgetType<WText>(view.get());
  EXPECT_GE(textCount, 1) << "Should have at least 1 text element (title)";

  session.username = "";
  session.role = 0;
}

// Test line breaks
TEST(ProjectDashboardViewGUI, HasLineBreaks)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "user";
  session.role = 0;

  auto view = std::make_unique<ProjectDashboardView>(0);

  int breakCount = countWidgetType<WBreak>(view.get());
  EXPECT_GE(breakCount, 1) << "Should have at least 1 line break for layout";

  session.username = "";
  session.role = 0;
}

// Test table structure (headers)
TEST(ProjectDashboardViewTable, HasTableHeaders)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "user";
  session.role = 0;

  auto view = std::make_unique<ProjectDashboardView>(0);

  // Find the table widget
  WTable* table = nullptr;
  for (int i = 0; i < view->count(); ++i) {
    table = dynamic_cast<WTable*>(view->widget(i));
    if (table)
      break;
  }

  ASSERT_NE(table, nullptr) << "Table should exist in view";
  EXPECT_EQ(table->headerCount(), 6) << "Table should have 6 header columns";

  session.username = "";
  session.role = 0;
}

// Test table has correct number of columns
TEST(ProjectDashboardViewTable, HasSixColumns)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "user";
  session.role = 0;

  auto view = std::make_unique<ProjectDashboardView>(0);

  // Find the table widget
  WTable* table = nullptr;
  for (int i = 0; i < view->count(); ++i) {
    table = dynamic_cast<WTable*>(view->widget(i));
    if (table)
      break;
  }

  ASSERT_NE(table, nullptr) << "Table should exist in view";
  EXPECT_GE(table->columnCount(), 6)
    << "Table should have at least 6 columns (Project ID, Title, Owner Name, "
       "Owner Email, Description, Actions)";

  session.username = "";
  session.role = 0;
}

// Test that table has at least header row
TEST(ProjectDashboardViewTable, HasAtLeastHeaderRow)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "user";
  session.role = 0;

  auto view = std::make_unique<ProjectDashboardView>(0);

  // Find the table widget
  WTable* table = nullptr;
  for (int i = 0; i < view->count(); ++i) {
    table = dynamic_cast<WTable*>(view->widget(i));
    if (table)
      break;
  }

  ASSERT_NE(table, nullptr) << "Table should exist in view";
  EXPECT_GE(table->rowCount(), 1)
    << "Table should have at least 1 row (header)";

  session.username = "";
  session.role = 0;
}

// Test admin view has more widgets than user view
TEST(ProjectDashboardViewComparison, AdminHasMoreWidgets)
{
  Wt::Test::WTestEnvironment env1;
  WApplication app1(env1);

  session.username = "admin";
  session.role = 1;
  auto adminView = std::make_unique<ProjectDashboardView>(1);
  int adminCount = adminView->count();

  Wt::Test::WTestEnvironment env2;
  WApplication app2(env2);

  session.username = "user";
  session.role = 0;
  auto userView = std::make_unique<ProjectDashboardView>(0);
  int userCount = userView->count();

  EXPECT_GT(adminCount, userCount)
    << "Admin view should have more widgets than user view (has admin buttons)";

  session.username = "";
  session.role = 0;
}
