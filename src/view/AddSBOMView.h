/*
 * AddSBOMView.h
 *
 * This view provides a form for creating or editing SBOM components within
 * an existing project. Users may enter component metadata including name,
 * version, license, origin, and description. The view also enforces
 * permission rules so that only the project owner or an admin may edit SBOMs.
 *
 */

#ifndef ADD_SBOM_VIEW_H
#define ADD_SBOM_VIEW_H

#include <Wt/WContainerWidget.h>
#include <string>

#include "../model/SBOM.h"

namespace Wt {
  class WLineEdit;
  class WTextArea;
  class WPushButton;
  class WText;
}

class AddSBOMView : public Wt::WContainerWidget
{
public:
  explicit AddSBOMView(const std::string& projectID);
  AddSBOMView(const std::string& projectID, const SBOM& existing);

private:
  void buildUI();

  std::string projectID_;
  bool editMode_ { false };
  SBOM existing_;

  Wt::WLineEdit* nameEdit { nullptr };
  Wt::WLineEdit* versionEdit { nullptr };
  Wt::WLineEdit* licenseEdit { nullptr };
  Wt::WLineEdit* originEdit { nullptr };
  Wt::WTextArea* descEdit { nullptr };
  Wt::WText* feedback { nullptr };
};

#endif

