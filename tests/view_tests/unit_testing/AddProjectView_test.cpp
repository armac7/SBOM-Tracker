/*
 * GUI Tests for AddProjectView
 */

#include <Wt/Test/WTestEnvironment.h>
#include <Wt/WApplication.h>
#include <Wt/WBreak.h>
#include <Wt/WLineEdit.h>
#include <Wt/WPushButton.h>
#include <Wt/WText.h>
#include <gtest/gtest.h>

#include "../../src/view/AddProjectView.h"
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

// Test that AddProjectView can be created with admin role
TEST(AddProjectViewBasic, ViewCreatesAdmin)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "admin";
  session.role = 1;

  auto view = std::make_unique<AddProjectView>(1);

  ASSERT_NE(view, nullptr) << "AddProjectView should be created for admin";

  session.username = "";
  session.role = 0;
}

// Test that AddProjectView can be created with user role
TEST(AddProjectViewBasic, ViewCreatesUser)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "user";
  session.role = 0;

  auto view = std::make_unique<AddProjectView>(0);

  ASSERT_NE(view, nullptr)
    << "AddProjectView should be created for regular user";

  session.username = "";
  session.role = 0;
}

// Test that view has children
TEST(AddProjectViewBasic, ViewHasChildren)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "user";
  session.role = 0;

  auto view = std::make_unique<AddProjectView>(0);

  // The view should have multiple widgets
  EXPECT_GT(view->count(), 0) << "View should contain widgets";

  session.username = "";
  session.role = 0;
}

// Test input fields (3 WLineEdit fields)
TEST(AddProjectViewGUI, HasThreeInputFields)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "user";
  session.role = 0;

  auto view = std::make_unique<AddProjectView>(0);

  int inputCount = countWidgetType<WLineEdit>(view.get());
  EXPECT_EQ(inputCount, 3)
    << "Should have 3 input fields (Project ID, Title, Description)";

  session.username = "";
  session.role = 0;
}

// Test buttons (Save and Cancel)
TEST(AddProjectViewGUI, HasTwoButtons)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "user";
  session.role = 0;

  auto view = std::make_unique<AddProjectView>(0);

  int buttonCount = countWidgetType<WPushButton>(view.get());
  EXPECT_EQ(buttonCount, 2) << "Should have 2 buttons (Save, Cancel)";

  session.username = "";
  session.role = 0;
}

// Test text labels
TEST(AddProjectViewGUI, HasTextLabels)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "user";
  session.role = 0;

  auto view = std::make_unique<AddProjectView>(0);

  int textCount = countWidgetType<WText>(view.get());
  EXPECT_GE(textCount, 4)
    << "Should have at least 4 text elements (title, 3 labels, feedback)";

  session.username = "";
  session.role = 0;
}

// Test line breaks
TEST(AddProjectViewGUI, HasLineBreaks)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "user";
  session.role = 0;

  auto view = std::make_unique<AddProjectView>(0);

  int breakCount = countWidgetType<WBreak>(view.get());
  EXPECT_GE(breakCount, 4) << "Should have at least 4 line breaks for layout";

  session.username = "";
  session.role = 0;
}

// Test total widget count
TEST(AddProjectViewGUI, HasExpectedWidgetCount)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "user";
  session.role = 0;

  auto view = std::make_unique<AddProjectView>(0);

  // Should have: title, break, 3x(label, input, break), feedback, break, 2
  // buttons Total: 1 + 1 + 9 + 1 + 1 + 2 = 15 widgets
  EXPECT_GE(view->count(), 15) << "View should have at least 15 widgets";

  session.username = "";
  session.role = 0;
}

// Test that admin and user views have same structure
TEST(AddProjectViewComparison, AdminAndUserSameStructure)
{
  Wt::Test::WTestEnvironment env1;
  WApplication app1(env1);

  session.username = "admin";
  session.role = 1;
  auto adminView = std::make_unique<AddProjectView>(1);
  int adminCount = adminView->count();

  Wt::Test::WTestEnvironment env2;
  WApplication app2(env2);

  session.username = "user";
  session.role = 0;
  auto userView = std::make_unique<AddProjectView>(0);
  int userCount = userView->count();

  EXPECT_EQ(adminCount, userCount)
    << "Admin and user views should have same structure for AddProjectView";

  session.username = "";
  session.role = 0;
}

// Test that view has all required input fields
TEST(AddProjectViewGUI, HasAllRequiredFields)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "user";
  session.role = 0;

  auto view = std::make_unique<AddProjectView>(0);

  int inputCount = countWidgetType<WLineEdit>(view.get());
  int buttonCount = countWidgetType<WPushButton>(view.get());

  EXPECT_EQ(inputCount, 3) << "Should have 3 input fields";
  EXPECT_EQ(buttonCount, 2) << "Should have 2 buttons";

  session.username = "";
  session.role = 0;
}
