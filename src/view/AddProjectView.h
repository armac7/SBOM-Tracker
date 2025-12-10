/*
 * AddProjectView.h
 *
 * This view allows an authenticated user to create a new SBOM project by
 * entering a project ID, title, and description. It validates user input and
 * interacts with the User model to save the new project.
 *
 */

#ifndef ADDPROJECTVIEW_H
#define ADDPROJECTVIEW_H

#include <Wt/WContainerWidget.h>

namespace Wt {
  class WLineEdit;
  class WPushButton;
  class WText;
}

class AddProjectView : public Wt::WContainerWidget
{
public:
  explicit AddProjectView(int role);

private:
  void buildUI();

  int role_;
  Wt::WLineEdit* projectIDEdit { nullptr };
  Wt::WLineEdit* titleEdit { nullptr };
  Wt::WLineEdit* descEdit { nullptr };
  Wt::WText* feedback { nullptr };
};

#endif

