/*
 * GUI Tests for AddSBOMView
 */

#include <Wt/Test/WTestEnvironment.h>
#include <Wt/WApplication.h>
#include <Wt/WBreak.h>
#include <Wt/WLineEdit.h>
#include <Wt/WPushButton.h>
#include <Wt/WText.h>
#include <Wt/WTextArea.h>
#include <gtest/gtest.h>

#include "../../src/model/SBOM.h"
#include "../../src/view/AddSBOMView.h"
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

// Test that AddSBOMView can be created in add mode
TEST(AddSBOMViewBasic, ViewCreatesAddMode)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "user";
  session.role = 0;

  auto view = std::make_unique<AddSBOMView>("project123");

  ASSERT_NE(view, nullptr) << "AddSBOMView should be created in add mode";

  session.username = "";
  session.role = 0;
}

// Test that AddSBOMView can be created in edit mode
TEST(AddSBOMViewBasic, ViewCreatesEditMode)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "user";
  session.role = 0;

  SBOM existingSBOM;
  existingSBOM.projectID = "project123";
  existingSBOM.sbomID = "sbom456";
  existingSBOM.componentName = "React";
  existingSBOM.versionNumber = "18.2.1";
  existingSBOM.licenseType = "MIT";
  existingSBOM.sourceOrigin = "npm";
  existingSBOM.description = "A JavaScript library";

  auto view = std::make_unique<AddSBOMView>("project123", existingSBOM);

  ASSERT_NE(view, nullptr) << "AddSBOMView should be created in edit mode";

  session.username = "";
  session.role = 0;
}

// Test that view has children
TEST(AddSBOMViewBasic, ViewHasChildren)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "user";
  session.role = 0;

  auto view = std::make_unique<AddSBOMView>("project123");

  // The view should have multiple widgets
  EXPECT_GT(view->count(), 0) << "View should contain widgets";

  session.username = "";
  session.role = 0;
}

// Test input fields (4 WLineEdit fields)
TEST(AddSBOMViewGUI, HasFourInputFields)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "user";
  session.role = 0;

  auto view = std::make_unique<AddSBOMView>("project123");

  int inputCount = countWidgetType<WLineEdit>(view.get());
  EXPECT_EQ(inputCount, 4)
    << "Should have 4 input fields (name, version, license, origin)";

  session.username = "";
  session.role = 0;
}

// Test text area for description
TEST(AddSBOMViewGUI, HasTextArea)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "user";
  session.role = 0;

  auto view = std::make_unique<AddSBOMView>("project123");

  int textAreaCount = countWidgetType<WTextArea>(view.get());
  EXPECT_EQ(textAreaCount, 1) << "Should have 1 text area (description)";

  session.username = "";
  session.role = 0;
}

// Test buttons in add mode
TEST(AddSBOMViewMode, AddModeHasTwoButtons)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "user";
  session.role = 0;

  auto view = std::make_unique<AddSBOMView>("project123");

  int buttonCount = countWidgetType<WPushButton>(view.get());
  EXPECT_EQ(buttonCount, 2) << "Should have 2 buttons (Save Component, Cancel)";

  session.username = "";
  session.role = 0;
}

// Test buttons in edit mode
TEST(AddSBOMViewMode, EditModeHasTwoButtons)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "user";
  session.role = 0;

  SBOM existingSBOM;
  existingSBOM.projectID = "project123";
  existingSBOM.sbomID = "sbom456";
  existingSBOM.componentName = "React";
  existingSBOM.versionNumber = "18.2.1";
  existingSBOM.licenseType = "MIT";
  existingSBOM.sourceOrigin = "npm";
  existingSBOM.description = "A JavaScript library";

  auto view = std::make_unique<AddSBOMView>("project123", existingSBOM);

  int buttonCount = countWidgetType<WPushButton>(view.get());
  EXPECT_EQ(buttonCount, 2) << "Should have 2 buttons (Save Changes, Cancel)";

  session.username = "";
  session.role = 0;
}

// Test text labels
TEST(AddSBOMViewGUI, HasTextLabels)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "user";
  session.role = 0;

  auto view = std::make_unique<AddSBOMView>("project123");

  int textCount = countWidgetType<WText>(view.get());
  EXPECT_GE(textCount, 6)
    << "Should have at least 6 text elements (title, 5 labels, feedback)";

  session.username = "";
  session.role = 0;
}

// Test line breaks
TEST(AddSBOMViewGUI, HasLineBreaks)
{
  Wt::Test::WTestEnvironment env;
  WApplication app(env);

  session.username = "user";
  session.role = 0;

  auto view = std::make_unique<AddSBOMView>("project123");

  int breakCount = countWidgetType<WBreak>(view.get());
  EXPECT_GE(breakCount, 6) << "Should have at least 6 line breaks for layout";

  session.username = "";
  session.role = 0;
}

// Test that edit mode pre-fills fields (by checking widget count is same)
TEST(AddSBOMViewMode, EditModeHasSameWidgetCount)
{
  Wt::Test::WTestEnvironment env1;
  WApplication app1(env1);

  session.username = "user";
  session.role = 0;
  auto addView = std::make_unique<AddSBOMView>("project123");
  int addCount = addView->count();

  Wt::Test::WTestEnvironment env2;
  WApplication app2(env2);

  SBOM existingSBOM;
  existingSBOM.projectID = "project123";
  existingSBOM.sbomID = "sbom456";
  existingSBOM.componentName = "React";
  existingSBOM.versionNumber = "18.2.1";
  existingSBOM.licenseType = "MIT";
  existingSBOM.sourceOrigin = "npm";
  existingSBOM.description = "A JavaScript library";

  session.username = "user";
  session.role = 0;
  auto editView = std::make_unique<AddSBOMView>("project123", existingSBOM);
  int editCount = editView->count();

  EXPECT_EQ(addCount, editCount)
    << "Add mode and edit mode should have same number of widgets";

  session.username = "";
  session.role = 0;
}

// Test that both modes have same number of input fields
TEST(AddSBOMViewMode, BothModesHaveSameInputCount)
{
  Wt::Test::WTestEnvironment env1;
  WApplication app1(env1);

  session.username = "user";
  session.role = 0;
  auto addView = std::make_unique<AddSBOMView>("project123");
  int addInputs = countWidgetType<WLineEdit>(addView.get());

  Wt::Test::WTestEnvironment env2;
  WApplication app2(env2);

  SBOM existingSBOM;
  existingSBOM.projectID = "project123";
  existingSBOM.sbomID = "sbom456";
  existingSBOM.componentName = "React";
  existingSBOM.versionNumber = "18.2.1";
  existingSBOM.licenseType = "MIT";
  existingSBOM.sourceOrigin = "npm";
  existingSBOM.description = "A JavaScript library";

  session.username = "user";
  session.role = 0;
  auto editView = std::make_unique<AddSBOMView>("project123", existingSBOM);
  int editInputs = countWidgetType<WLineEdit>(editView.get());

  EXPECT_EQ(addInputs, editInputs)
    << "Both modes should have same number of input fields (4)";
  EXPECT_EQ(addInputs, 4) << "Should have 4 input fields";

  session.username = "";
  session.role = 0;
}

// Test that both modes have same number of buttons
TEST(AddSBOMViewMode, BothModesHaveSameButtonCount)
{
  Wt::Test::WTestEnvironment env1;
  WApplication app1(env1);

  session.username = "user";
  session.role = 0;
  auto addView = std::make_unique<AddSBOMView>("project123");
  int addButtons = countWidgetType<WPushButton>(addView.get());

  Wt::Test::WTestEnvironment env2;
  WApplication app2(env2);

  SBOM existingSBOM;
  existingSBOM.projectID = "project123";
  existingSBOM.sbomID = "sbom456";
  existingSBOM.componentName = "React";
  existingSBOM.versionNumber = "18.2.1";
  existingSBOM.licenseType = "MIT";
  existingSBOM.sourceOrigin = "npm";
  existingSBOM.description = "A JavaScript library";

  session.username = "user";
  session.role = 0;
  auto editView = std::make_unique<AddSBOMView>("project123", existingSBOM);
  int editButtons = countWidgetType<WPushButton>(editView.get());

  EXPECT_EQ(addButtons, editButtons)
    << "Both modes should have same number of buttons (2)";
  EXPECT_EQ(addButtons, 2) << "Should have 2 buttons";

  session.username = "";
  session.role = 0;
}
