/*
 * AdminAddUserView.h
 *
 * This view provides a form that allows administrators to add new user
 * accounts into the SBOM Management System. It collects username, password,
 * full name, and email. This version is a placeholder that only validates
 * input and displays success feedback.
 *
 */

#ifndef ADMIN_ADD_USER_VIEW_H
#define ADMIN_ADD_USER_VIEW_H

#include <Wt/WContainerWidget.h>

namespace Wt {
  class WLineEdit;
  class WPasswordEdit;
  class WText;
}

class AdminAddUserView : public Wt::WContainerWidget
{
public:
  AdminAddUserView();

private:
  void buildUI();

  Wt::WLineEdit* usernameEdit { nullptr };
  Wt::WPasswordEdit* passwordEdit { nullptr };
  Wt::WLineEdit* fullNameEdit { nullptr };
  Wt::WLineEdit* emailEdit { nullptr };
  Wt::WText* feedback { nullptr };
};

#endif

