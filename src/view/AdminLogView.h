/*
 * AdminLogView.h
 *
 * This view displays all system activity logs for administrative review.  
 * It loads entries from logs.txt and renders them in a formatted WTable, 
 * including log ID, user ID, timestamp, action type, and affected entry.
 *
 */

#ifndef ADMIN_LOG_VIEW_H
#define ADMIN_LOG_VIEW_H

#include <Wt/WContainerWidget.h>

namespace Wt {
  class WTable;
  class WPushButton;
  class WText;
}

class AdminLogView : public Wt::WContainerWidget
{
public:
  AdminLogView();

private:
  void buildUI();
};

#endif

