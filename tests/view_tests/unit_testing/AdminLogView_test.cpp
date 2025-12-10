// GUI Tests for AdminLogView

#include <Wt/Test/WTestEnvironment.h>
#include <Wt/WApplication.h>
#include <Wt/WBreak.h>
#include <Wt/WPushButton.h>
#include <Wt/WTable.h>
#include <Wt/WText.h>
#include <gtest/gtest.h>

#include "../../src/view/AdminLogView.h"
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

// Test that AdminLogView can be created
TEST(AdminLogViewBasic, ViewCreates)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "admin";
  session.role = 1;

  auto view = std::make_unique<AdminLogView>();

  ASSERT_NE(view, nullptr) << "AdminLogView should be created";

  session.username = "";
  session.role = 0;
}

// Test that view has children
TEST(AdminLogViewBasic, ViewHasChildren)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "admin";
  session.role = 1;

  auto view = std::make_unique<AdminLogView>();

  // The view should have multiple widgets
  EXPECT_GT(view->count(), 0) << "View should contain widgets";

  session.username = "";
  session.role = 0;
}

// Test back button
TEST(AdminLogViewGUI, HasBackButton)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "admin";
  session.role = 1;

  auto view = std::make_unique<AdminLogView>();

  int buttonCount = countWidgetType<WPushButton>(view.get());
  EXPECT_EQ(buttonCount, 1) << "Should have 1 button (Back to Dashboard)";

  session.username = "";
  session.role = 0;
}

// Test for log table
TEST(AdminLogViewGUI, HasLogTable)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "admin";
  session.role = 1;

  auto view = std::make_unique<AdminLogView>();

  int tableCount = countWidgetType<WTable>(view.get());
  EXPECT_EQ(tableCount, 1) << "Should have 1 table for activity logs";

  session.username = "";
  session.role = 0;
}

// Test text labels
TEST(AdminLogViewGUI, HasTextLabels)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "admin";
  session.role = 1;

  auto view = std::make_unique<AdminLogView>();

  int textCount = countWidgetType<WText>(view.get());
  EXPECT_GE(textCount, 1) << "Should have at least 1 text element (title)";

  session.username = "";
  session.role = 0;
}

// Test line breaks
TEST(AdminLogViewGUI, HasLineBreaks)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "admin";
  session.role = 1;

  auto view = std::make_unique<AdminLogView>();

  int breakCount = countWidgetType<WBreak>(view.get());
  EXPECT_GE(breakCount, 1) << "Should have at least 1 line break for layout";

  session.username = "";
  session.role = 0;
}

// Test table structure (headers)
TEST(AdminLogViewTable, HasTableHeaders)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "admin";
  session.role = 1;

  auto view = std::make_unique<AdminLogView>();

  // Find the table widget
  WTable* table = nullptr;
  for (int i = 0; i < view->count(); ++i) {
    table = dynamic_cast<WTable*>(view->widget(i));
    if (table)
      break;
  }

  ASSERT_NE(table, nullptr) << "Table should exist in view";
  EXPECT_EQ(table->headerCount(), 4) << "Table should have 4 header rows";

  session.username = "";
  session.role = 0;
}

// Test table has correct number of columns
TEST(AdminLogViewTable, HasFourColumns)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "admin";
  session.role = 1;

  auto view = std::make_unique<AdminLogView>();

  // Find the table widget
  WTable* table = nullptr;
  for (int i = 0; i < view->count(); ++i) {
    table = dynamic_cast<WTable*>(view->widget(i));
    if (table)
      break;
  }

  ASSERT_NE(table, nullptr) << "Table should exist in view";
  EXPECT_GE(table->columnCount(), 4) << "Table should have at least 4 columns "
                                        "(Timestamp, User, Action, Details)";

  session.username = "";
  session.role = 0;
}

// Test that table has at least header row
TEST(AdminLogViewTable, HasAtLeastHeaderRow)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "admin";
  session.role = 1;

  auto view = std::make_unique<AdminLogView>();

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

// Test total widget count
TEST(AdminLogViewGUI, HasExpectedWidgetCount)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "admin";
  session.role = 1;

  auto view = std::make_unique<AdminLogView>();

  // Should have: title, break, back button, break, table
  EXPECT_GE(view->count(), 5) << "View should have at least 5 widgets";

  session.username = "";
  session.role = 0;
}
