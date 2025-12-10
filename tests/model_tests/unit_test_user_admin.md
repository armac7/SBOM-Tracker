# Unit Test Template
**Date:** 12-04-2025 \
**Tested by:** Divine\
**Observed by:** Audrey\
**What I tested:** user and admin

---

# What is this test about?
**User**
* Creating Projects: ensures that a regular user can create a new project
* Duplicate Prevention: ensures users can't create two projects with the same id
* Editing Projects: ensures that users can update a porject's name and description
* Deleting Projects: ensures that users can delete their projects
* Exporting Projects: ensures that users can export a project to a CSV file

**Admin**
* Admin Inheritance: ensures that admins have the same capabilities as regular users
* Creating Users: ensures that admin can create new user accounts
* Duplicate Prevention: ensures that admin can't create two users with the same username
* Deleting Users: ensure that admin can delete user accounts 
* Self-Deletion Prevention: ensure that admin can't delete themself
* Non-Existent User: ensure that it returns false if trying to delete a user that doesn't exist 

---

# Result
* [X] Passed
* [] Failed

---

# Requirements met
* AA2
* AA3
* AA3.1
* AA3.2
* AA3.3
* AA3.4
* PM1
* DT1
* DE1
* DE2
* SM1

