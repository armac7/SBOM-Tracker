/*
 * GUI Tests for AddUserView
 */

#include <Wt/Test/WTestEnvironment.h>
#include <Wt/WApplication.h>
#include <Wt/WBreak.h>
#include <Wt/WCheckBox.h>
#include <Wt/WLineEdit.h>
#include <Wt/WPushButton.h>
#include <Wt/WText.h>
#include <gtest/gtest.h>

#include "../../src/model/admin.h"
#include "../../src/view/AddUserView.h"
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

// Test that AddUserView can be created
TEST(AddUserViewBasic, ViewCreates)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "admin";
  session.role = 1;

  Admin admin("admin", "Admin", "admin@test.com");
  auto view = std::make_unique<AddUserView>(&admin);

  ASSERT_NE(view, nullptr) << "AddUserView should be created";

  session.username = "";
  session.role = 0;
}

// Test that view has children
TEST(AddUserViewBasic, ViewHasChildren)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "admin";
  session.role = 1;

  Admin admin("admin", "Admin", "admin@test.com");
  auto view = std::make_unique<AddUserView>(&admin);

  // The view should have 20 widgets (labels, inputs, buttons, breaks, etc.)
  EXPECT_EQ(view->count(), 20) << "View should contain 20 widgets";

  session.username = "";
  session.role = 0;
}

// Test input fields
TEST(AddUserViewGUI, HasFourInputFields)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "admin";
  session.role = 1;

  Admin admin("admin", "Admin", "admin@test.com");
  auto view = std::make_unique<AddUserView>(&admin);

  int inputCount = countWidgetType<WLineEdit>(view.get());
  EXPECT_EQ(inputCount, 4)
    << "Should have 4 input fields (username, fullname, email, password)";

  session.username = "";
  session.role = 0;
}

// Test buttons
TEST(AddUserViewGUI, HasTwoButtons)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "admin";
  session.role = 1;

  Admin admin("admin", "Admin", "admin@test.com");
  auto view = std::make_unique<AddUserView>(&admin);

  int buttonCount = countWidgetType<WPushButton>(view.get());
  EXPECT_EQ(buttonCount, 2) << "Should have 2 buttons (Save, Cancel)";

  session.username = "";
  session.role = 0;
}

// Test checkbox
TEST(AddUserViewGUI, HasOneCheckbox)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "admin";
  session.role = 1;

  Admin admin("admin", "Admin", "admin@test.com");
  auto view = std::make_unique<AddUserView>(&admin);

  int checkboxCount = countWidgetType<WCheckBox>(view.get());
  EXPECT_EQ(checkboxCount, 1) << "Should have 1 checkbox (Admin privileges)";

  session.username = "";
  session.role = 0;
}

// Test text labels
TEST(AddUserViewGUI, HasTextLabels)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "admin";
  session.role = 1;

  Admin admin("admin", "Admin", "admin@test.com");
  auto view = std::make_unique<AddUserView>(&admin);

  int textCount = countWidgetType<WText>(view.get());
  EXPECT_GE(textCount, 5)
    << "Should have at least 5 text elements (title, labels, feedback)";

  session.username = "";
  session.role = 0;
}

// Test line breaks
TEST(AddUserViewGUI, HasLineBreaks)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "admin";
  session.role = 1;

  Admin admin("admin", "Admin", "admin@test.com");
  auto view = std::make_unique<AddUserView>(&admin);

  int breakCount = countWidgetType<WBreak>(view.get());
  EXPECT_GT(breakCount, 5) << "Should have multiple line breaks for layout";

  session.username = "";
  session.role = 0;
}
