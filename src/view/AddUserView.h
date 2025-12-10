/*
 * AddUserView.h
 *
 * This view allows an administrator to create a new user account within the
 * SBOM Management System. The form collects username, email, full name,
 * password, and an optional admin flag. Validation is performed before the
 * user is added to the system.
 *
 */

#ifndef ADDUSERVIEW_H
#define ADDUSERVIEW_H

#include "admin.h"
#include <Wt/WContainerWidget.h>

namespace Wt {
  class WLineEdit;
  class WPushButton;
  class WText;
  class WCheckBox;
}

class AddUserView : public Wt::WContainerWidget
{
public:
  explicit AddUserView(Admin* admin);

private:
  void buildUI();

  Admin* admin_ { nullptr };
  Wt::WLineEdit* userNameEdit { nullptr };
  Wt::WLineEdit* userEmailEdit { nullptr };
  Wt::WLineEdit* fullNameEdit { nullptr };
  Wt::WLineEdit* passwordEdit { nullptr };
  Wt::WCheckBox* adminCheckBox { nullptr };
  Wt::WText* feedback { nullptr };
};

#endif

