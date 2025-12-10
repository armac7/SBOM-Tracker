/*
 * File: SBOMEntryListView.h
 * Description:
 *   Declares the SBOMEntryListView class, which displays all SBOM components
 *   for a selected project. Supports viewing, searching, editing, deleting,
 *   and exporting SBOM entries depending on the user's role and edit mode.
 */

#ifndef SBOMENTRYLISTVIEW_H
#define SBOMENTRYLISTVIEW_H

#include <Wt/WContainerWidget.h>
#include <string>
#include <vector>

namespace Wt {
  class WTable;
  class WPushButton;
  class WText;
  class WLineEdit;
}

struct SBOM;

class SBOMEntryListView : public Wt::WContainerWidget
{
public:
  SBOMEntryListView(bool editMode, int role, const std::string& projectID);

private:
  void buildUI(bool editMode);

  // Helper for search filtering
  void filterRows(Wt::WTable* table,
                  const std::vector<SBOM>& rows,
                  const std::string& text);

  bool editMode_;
  int role_;
  std::string projectID_;
};

#endif

