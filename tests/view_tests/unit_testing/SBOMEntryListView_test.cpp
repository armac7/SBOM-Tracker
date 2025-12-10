/*
 * GUI Tests for SBOMEntryListView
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

#include "../../src/view/SBOMEntryListView.h"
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

// Test that SBOMEntryListView can be created in view mode
TEST(SBOMEntryListViewBasic, ViewCreatesViewMode)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "user";
  session.role = 0;

  auto view = std::make_unique<SBOMEntryListView>(false, 0, "project123");

  ASSERT_NE(view, nullptr)
    << "SBOMEntryListView should be created in view mode";

  session.username = "";
  session.role = 0;
}

// Test that SBOMEntryListView can be created in edit mode
TEST(SBOMEntryListViewBasic, ViewCreatesEditMode)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "user";
  session.role = 0;

  auto view = std::make_unique<SBOMEntryListView>(true, 0, "project123");

  ASSERT_NE(view, nullptr)
    << "SBOMEntryListView should be created in edit mode";

  session.username = "";
  session.role = 0;
}

// Test that view has children
TEST(SBOMEntryListViewBasic, ViewHasChildren)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "user";
  session.role = 0;

  auto view = std::make_unique<SBOMEntryListView>(false, 0, "project123");

  // The view should have multiple widgets
  EXPECT_GT(view->count(), 0) << "View should contain widgets";

  session.username = "";
  session.role = 0;
}

// Test that view mode has correct buttons (no Add Component button)
TEST(SBOMEntryListViewMode, ViewModeButtons)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "user";
  session.role = 0;

  auto view = std::make_unique<SBOMEntryListView>(false, 0, "project123");

  int buttonCount = countWidgetType<WPushButton>(view.get());
  // View mode should have: Export CSV, Back to Projects (2 buttons)
  EXPECT_EQ(buttonCount, 2)
    << "View mode should have 2 buttons (Export CSV, Back to Projects)";

  session.username = "";
  session.role = 0;
}

// Test that edit mode has Add Component button
TEST(SBOMEntryListViewMode, EditModeButtons)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "user";
  session.role = 0;

  auto view = std::make_unique<SBOMEntryListView>(true, 0, "project123");

  int buttonCount = countWidgetType<WPushButton>(view.get());
  // Edit mode should have: Add Component, Export CSV, Back to Projects (3
  // buttons)
  EXPECT_EQ(buttonCount, 3) << "Edit mode should have 3 buttons (Add "
                               "Component, Export CSV, Back to Projects)";

  session.username = "";
  session.role = 0;
}

// Test for search bar
TEST(SBOMEntryListViewGUI, HasSearchBar)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "user";
  session.role = 0;

  auto view = std::make_unique<SBOMEntryListView>(false, 0, "project123");

  int inputCount = countWidgetType<WLineEdit>(view.get());
  EXPECT_EQ(inputCount, 1) << "Should have 1 search bar";

  session.username = "";
  session.role = 0;
}

// Test for SBOM table
TEST(SBOMEntryListViewGUI, HasSBOMTable)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "user";
  session.role = 0;

  auto view = std::make_unique<SBOMEntryListView>(false, 0, "project123");

  int tableCount = countWidgetType<WTable>(view.get());
  EXPECT_EQ(tableCount, 1) << "Should have 1 table for SBOM entries";

  session.username = "";
  session.role = 0;
}

// Test text labels
TEST(SBOMEntryListViewGUI, HasTextLabels)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "user";
  session.role = 0;

  auto view = std::make_unique<SBOMEntryListView>(false, 0, "project123");

  int textCount = countWidgetType<WText>(view.get());
  EXPECT_GE(textCount, 1) << "Should have at least 1 text element (title)";

  session.username = "";
  session.role = 0;
}

// Test line breaks
TEST(SBOMEntryListViewGUI, HasLineBreaks)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "user";
  session.role = 0;

  auto view = std::make_unique<SBOMEntryListView>(false, 0, "project123");

  int breakCount = countWidgetType<WBreak>(view.get());
  EXPECT_GE(breakCount, 1) << "Should have at least 1 line break for layout";

  session.username = "";
  session.role = 0;
}

// Test table structure (headers) in view mode
TEST(SBOMEntryListViewTable, ViewModeHasTableHeaders)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "user";
  session.role = 0;

  auto view = std::make_unique<SBOMEntryListView>(false, 0, "project123");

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

// Test table has correct number of columns in view mode
TEST(SBOMEntryListViewTable, ViewModeHasFiveColumns)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "user";
  session.role = 0;

  auto view = std::make_unique<SBOMEntryListView>(false, 0, "project123");

  // Find the table widget
  WTable* table = nullptr;
  for (int i = 0; i < view->count(); ++i) {
    table = dynamic_cast<WTable*>(view->widget(i));
    if (table)
      break;
  }

  ASSERT_NE(table, nullptr) << "Table should exist in view";
  EXPECT_GE(table->columnCount(), 5)
    << "Table should have at least 5 columns in view mode (Name, Version, "
       "License, Source/Origin, Description)";

  session.username = "";
  session.role = 0;
}

// Test table has correct number of columns in edit mode (includes Actions)
TEST(SBOMEntryListViewTable, EditModeHasSixColumns)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "user";
  session.role = 0;

  auto view = std::make_unique<SBOMEntryListView>(true, 0, "project123");

  // Find the table widget
  WTable* table = nullptr;
  for (int i = 0; i < view->count(); ++i) {
    table = dynamic_cast<WTable*>(view->widget(i));
    if (table)
      break;
  }

  ASSERT_NE(table, nullptr) << "Table should exist in view";
  EXPECT_GE(table->columnCount(), 6)
    << "Table should have at least 6 columns in edit mode (Name, Version, "
       "License, Source/Origin, Description, Actions)";

  session.username = "";
  session.role = 0;
}

// Test that table has at least header row
TEST(SBOMEntryListViewTable, HasAtLeastHeaderRow)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "user";
  session.role = 0;

  auto view = std::make_unique<SBOMEntryListView>(false, 0, "project123");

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

// Test edit mode has more widgets than view mode
TEST(SBOMEntryListViewComparison, EditModeHasMoreWidgets)
{
  Wt::Test::WTestEnvironment env1;
  WApplication app1(env1);

  session.username = "user";
  session.role = 0;
  auto editView = std::make_unique<SBOMEntryListView>(true, 0, "project123");
  int editCount = editView->count();

  Wt::Test::WTestEnvironment env2;
  WApplication app2(env2);

  session.username = "user";
  session.role = 0;
  auto viewView = std::make_unique<SBOMEntryListView>(false, 0, "project123");
  int viewCount = viewView->count();

  EXPECT_GT(editCount, viewCount) << "Edit mode should have more widgets than "
                                     "view mode (has Add Component button)";

  session.username = "";
  session.role = 0;
}
