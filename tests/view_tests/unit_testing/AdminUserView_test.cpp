/*
 * GUI Tests for AdminUserView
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

#include "../../src/view/AdminUserView.h"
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

// Test that AdminUserView can be created
TEST(AdminUserViewBasic, ViewCreates)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "admin";
  session.role = 1;

  auto view = std::make_unique<AdminUserView>();

  ASSERT_NE(view, nullptr) << "AdminUserView should be created";

  session.username = "";
  session.role = 0;
}

// Test that view has children
TEST(AdminUserViewBasic, ViewHasChildren)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "admin";
  session.role = 1;

  auto view = std::make_unique<AdminUserView>();

  // The view should have multiple widgets (title, buttons, breaks, table, etc.)
  EXPECT_GT(view->count(), 0) << "View should contain widgets";

  session.username = "";
  session.role = 0;
}

// Test buttons
TEST(AdminUserViewGUI, HasBackButton)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "admin";
  session.role = 1;

  auto view = std::make_unique<AdminUserView>();

  int buttonCount = countWidgetType<WPushButton>(view.get());
  EXPECT_GE(buttonCount, 1)
    << "Should have at least 1 button (Back to Dashboard)";

  session.username = "";
  session.role = 0;
}

// Test Add User button
TEST(AdminUserViewGUI, HasAddUserButton)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "admin";
  session.role = 1;

  auto view = std::make_unique<AdminUserView>();

  int buttonCount = countWidgetType<WPushButton>(view.get());
  EXPECT_GE(buttonCount, 2)
    << "Should have at least 2 buttons (Back to Dashboard, Add User)";

  session.username = "";
  session.role = 0;
}

// Test for user table
TEST(AdminUserViewGUI, HasUserTable)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "admin";
  session.role = 1;

  auto view = std::make_unique<AdminUserView>();

  int tableCount = countWidgetType<WTable>(view.get());
  EXPECT_EQ(tableCount, 1) << "Should have 1 table for user management";

  session.username = "";
  session.role = 0;
}

// Test text labels
TEST(AdminUserViewGUI, HasTextLabels)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "admin";
  session.role = 1;

  auto view = std::make_unique<AdminUserView>();

  int textCount = countWidgetType<WText>(view.get());
  EXPECT_GE(textCount, 1) << "Should have at least 1 text element (title)";

  session.username = "";
  session.role = 0;
}

// Test line breaks
TEST(AdminUserViewGUI, HasLineBreaks)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "admin";
  session.role = 1;

  auto view = std::make_unique<AdminUserView>();

  int breakCount = countWidgetType<WBreak>(view.get());
  EXPECT_GE(breakCount, 1) << "Should have at least 1 line break for layout";

  session.username = "";
  session.role = 0;
}

// Test table structure (headers)
TEST(AdminUserViewTable, HasTableHeaders)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "admin";
  session.role = 1;

  auto view = std::make_unique<AdminUserView>();

  // Find the table widget
  WTable* table = nullptr;
  for (int i = 0; i < view->count(); ++i) {
    table = dynamic_cast<WTable*>(view->widget(i));
    if (table)
      break;
  }

  ASSERT_NE(table, nullptr) << "Table should exist in view";
  EXPECT_EQ(table->headerCount(), 1) << "Table should have 1 header row";

  session.username = "";
  session.role = 0;
}

// Test table has correct number of columns
TEST(AdminUserViewTable, HasFourColumns)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "admin";
  session.role = 1;

  auto view = std::make_unique<AdminUserView>();

  // Find the table widget
  WTable* table = nullptr;
  for (int i = 0; i < view->count(); ++i) {
    table = dynamic_cast<WTable*>(view->widget(i));
    if (table)
      break;
  }

  ASSERT_NE(table, nullptr) << "Table should exist in view";
  EXPECT_GE(table->columnCount(), 4)
    << "Table should have at least 4 columns (Username, Email, Role, Actions)";

  session.username = "";
  session.role = 0;
}

// Test that table has at least header row
TEST(AdminUserViewTable, HasAtLeastHeaderRow)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "admin";
  session.role = 1;

  auto view = std::make_unique<AdminUserView>();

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
