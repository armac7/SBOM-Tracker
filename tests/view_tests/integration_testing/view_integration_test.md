# Integration Test Document for View Team

 ## Test information

 Date:
Tester(2): Blake W, Josh
Observer(s): Blake W, Josh

 ## Items tested

 | Item under test                                      | Requirement ID | Test result |
| :---                                                | :---           |    :---:    |
| User login with valid username and password          | AA1            | PASS |
| Login denied with invalid username                   | AA1            | PASS |
| Login denied with invalid password                   | AA1            | PASS |
| Login denied with empty credentials                  | AA1            | PASS |
| Administrator creates a new user                     | AA2            | PASS |
| Administrator deletes an existing user               | AA2            | PASS |
| Newly created user can log in                        | AA2            | PASS |
| Create a new project                                 | PM1            | PASS |
| View existing projects after login                   | PM1            | PASS |
| Edit project details and verify persistence          | PM1            | PASS |
| Delete project and verify removal                    | PM1            | PASS |
| Add SBOM entry to a project                          | SM1            | PASS |
| Edit existing SBOM entry                             | SM1            | PASS |
| Delete SBOM entry                                    | SM1            | PASS |
| SBOM creation logged with timestamp                  | SM3            | PASS |
| SBOM modification logged with timestamp              | SM3            | PASS |
| SBOM deletion logged with timestamp                  | SM3            | PASS |
| Display dependency relationships for project         | DT1            | PASS |
| Export SBOM data as CSV file                         | DE1            | PASS |
| Exported CSV data matches project SBOM entries       | DE1            | PASS |
| Handle missing SBOM file without system crash        | ER1            | PASS |
| Handle malformed SBOM file with user-friendly error  | ER1, QR3       | PASS |
| Record user action audit entries                     | UA1            | PASS |
| Display intuitive menus and navigation               | UI3            | PASS |
| Display clear error messages to user                 | QR3            | PASS |

 [Back](README.md)
