# SBOM Entry List View Test
**Date:** 12-05-2024 \ 
**Tested by:** Blake Carter \ 
**What I tested:** SBOMEntryListView Component 

---

# What is this test about?
* SBOMEntryListView creates successfully in both view mode (editMode=false) and edit mode (editMode=true)
* View contains children widgets (count > 0)
* View mode has exactly 2 buttons (Export CSV, Back to Projects)
* Edit mode has exactly 3 buttons (Add Component, Export CSV, Back to Projects)
* View has exactly 1 WLineEdit for search functionality
* View contains exactly 1 WTable for displaying SBOM entries
* View has at least 1 WText element for the title
* View has at least 1 WBreak for layout
* Table has proper header structure (headerCount = 1)
* View mode table has at least 5 columns (Name, Version, License, Source/Origin, Description)
* Edit mode table has at least 6 columns (adds Actions column)
* Table has at least 1 row (header row minimum)
* Edit mode has more widgets than view mode (validates Add Component button presence)

---

# Result
* [x] Passed
* [ ] Failed

---

# Requirements met
* SM1
* AA3
* DE1
* UI3

---
