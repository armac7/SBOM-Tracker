/*
 * GUI Tests for LoginView
 */

#include <Wt/Test/WTestEnvironment.h>
#include <Wt/WApplication.h>
#include <Wt/WBreak.h>
#include <Wt/WLineEdit.h>
#include <Wt/WPasswordEdit.h>
#include <Wt/WPushButton.h>
#include <Wt/WText.h>
#include <gtest/gtest.h>

#include "../../src/view/LoginView.h"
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

// Test that LoginView can be created
TEST(LoginViewBasic, ViewCreates)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  auto view = std::make_unique<LoginView>();

  ASSERT_NE(view, nullptr) << "LoginView should be created";
}

// Test that view has children
TEST(LoginViewBasic, ViewHasChildren)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  auto view = std::make_unique<LoginView>();

  // The view should have multiple widgets
  EXPECT_GT(view->count(), 0) << "View should contain widgets";
}

// Test username input field (note: WPasswordEdit inherits from WLineEdit, so it
// counts both)
TEST(LoginViewGUI, HasUsernameField)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  auto view = std::make_unique<LoginView>();

  int inputCount = countWidgetType<WLineEdit>(view.get());
  EXPECT_EQ(inputCount, 2) << "Should have 2 WLineEdit-based fields (username "
                              "+ password which inherits from WLineEdit)";
}

// Test password input field
TEST(LoginViewGUI, HasPasswordField)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  auto view = std::make_unique<LoginView>();

  int passwordCount = countWidgetType<WPasswordEdit>(view.get());
  EXPECT_EQ(passwordCount, 1) << "Should have 1 password field";
}

// Test login button
TEST(LoginViewGUI, HasLoginButton)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  auto view = std::make_unique<LoginView>();

  int buttonCount = countWidgetType<WPushButton>(view.get());
  EXPECT_EQ(buttonCount, 1) << "Should have 1 login button";
}

// Test text labels
TEST(LoginViewGUI, HasTextLabels)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  auto view = std::make_unique<LoginView>();

  int textCount = countWidgetType<WText>(view.get());
  EXPECT_GE(textCount, 3) << "Should have at least 3 text elements (title, "
                             "username label, password label, feedback)";
}

// Test line breaks
TEST(LoginViewGUI, HasLineBreaks)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  auto view = std::make_unique<LoginView>();

  int breakCount = countWidgetType<WBreak>(view.get());
  EXPECT_GE(breakCount, 3) << "Should have at least 3 line breaks for layout";
}

// Test total widget count
TEST(LoginViewGUI, HasExpectedWidgetCount)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  auto view = std::make_unique<LoginView>();

  // Should have: title, break, username label, username input, break,
  // password label, password input, break, feedback, break, login button
  // Total: 11 widgets
  EXPECT_GE(view->count(), 11) << "View should have at least 11 widgets";
}

// Test that all required input fields exist
TEST(LoginViewGUI, HasAllInputFields)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  auto view = std::make_unique<LoginView>();

  int inputCount = countWidgetType<WLineEdit>(view.get());
  int passwordCount = countWidgetType<WPasswordEdit>(view.get());

  // WPasswordEdit inherits from WLineEdit, so inputCount includes both username
  // and password
  EXPECT_EQ(inputCount, 2)
    << "Should have 2 WLineEdit-based fields total (username + password)";
  EXPECT_EQ(passwordCount, 1) << "Should have 1 password field";
}
