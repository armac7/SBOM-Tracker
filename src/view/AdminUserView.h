/*
 * AdminUserView.h
 *
 * This view provides administrators with a user management interface.
 * It displays all users in a table, allows adding a new user, and
 * supports deleting existing users from users.txt, along with cascading
 * removal of their projects and SBOM entries.
 *
 */

#ifndef ADMIN_USER_VIEW_H
#define ADMIN_USER_VIEW_H

#include <Wt/WContainerWidget.h>

namespace Wt {
  class WTable;
  class WText;
  class WPushButton;
}

class AdminUserView : public Wt::WContainerWidget
{
public:
  AdminUserView();

private:
  void buildUI();
};

#endif

