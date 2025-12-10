# Project Dashboard View Test
**Date:** 12-05-2024 \ 
**Tested by:** Blake Carter \
**What I tested:** ProjectDashboardView Component 

---

# What is this test about?
* ProjectDashboardView creates successfully for both admin (role=1) and user (role=0)
* View contains children widgets (count > 0)
* Admin view has at least 4 buttons (Admin: Users, Admin: Logs, Logout, Add Project)
* User view has at least 2 buttons (Logout, Add Project)
* View contains exactly 1 WTable for displaying projects
* View has at least 2 text elements (title "Project Dashboard" and "Your Projects")
* View has at least 2 line breaks for layout
* Table has 6 header rows (using setHeaderCount(6) per implementation)
* Table has at least 6 columns (Project ID, Title, Owner Name, Owner Email, Description, Actions)
* Table has at least 1 row (header row)
* Admin view has more widgets than user view (verifies role-based differences
---

# Result
* [x] Passed
* [ ] Failed

---

# Requirements met
* PM1
* AA3
* AA2
* UI3
---
