# Unit Test Template
**Date:** 12-05-2024  
**Tested by:** Blake Carter
**What I tested:** AddProjectView Component 

---

# What is this test about?
* AddProjectView creates successfully for both admin (role=1) and user (role=0)
* View contains children widgets (count > 0)
* View has exactly 3 WLineEdit input fields (Project ID, Title, Description)
* View has exactly 2 WPushButton buttons (Save, Cancel)
* View has at least 4 WText elements (title "Add SBOM Project", 3 field labels, feedback area)
* View has at least 4 WBreak elements for proper layout
* View has at least 15 total widgets as designed
* Admin and user views have identical structure (no role-based UI differences for project creation)
* All required project fields are present per PM3 requirements
---

# Result
* [x] Passed
* [ ] Failed

---

# Requirements met
* PM1
* PM3
* UI3

---
