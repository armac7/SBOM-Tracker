/*
 * Name: Kenya Lopez
 * Date: 12/03/2025
 * File: ProjectDashboardView.h
 * Description:
 *   Declares the ProjectDashboardView class, which presents the main
 *   application dashboard for authenticated users. This interface displays
 *   project information, provides navigation to SBOM management, and exposes
 *   administrative controls for authorized administrator accounts.
 */

#ifndef PROJECT_DASHBOARD_VIEW_H
#define PROJECT_DASHBOARD_VIEW_H

#include <Wt/WContainerWidget.h>

namespace Wt {
  class WLineEdit;
  class WPushButton;
  class WTable;
  class WText;
}

class ProjectDashboardView : public Wt::WContainerWidget
{
public:
  explicit ProjectDashboardView(int role);

private:
  void buildUI();

  int role_;
  Wt::WTable* projectTable { nullptr };
};

#endif

