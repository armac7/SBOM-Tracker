# SBOM Tracker
This repository serves as a Software Bill of Materials Management System (SBOM). This helps identify libraries used and their dependencies in a software project. The SBOM tracks information relevant for various software projects, such as the version numbers, libraries and dependencies, potential vulnerabilities, and more. All of this is listed to assist the development team in maintaining an up-to-date record of third-party components utilized within a given software project.

*To see detailed information about this application check the [sbom software manual](https://cs.csis.work:4455/SBOM_Tracker/SBOM/src/branch/main/sdl/software_user_manual.pdf)*

## Compilation & Deployment
1. To compile this script navigate to `src/` and run `make`.  
2. To deploy this script use `make start`.
3. Navigate to the link using: http://cs.csis.work:(port available from the makefile) and begin using the application.  
4. After deploying make sure to run `make stop`.

*Note browser must support http*

## Repository Structure

### Folders

* src       - Source code and Makefile(s)
* src/model - model code
* src/view  - view code
* src/libs  - Software dependencies (libraries)
* tests     - Test code
* sdl       - Software development library
* .gitea    - Issue and Pull Request Templates

### Files

* .gitattributes - Configuration of file type settings
* .gitignore     - List of files to ignore on commits

## Software Peer Review Process

When a pull request (PR) is created the team member creating the PR will complete the pull request template. This template ensures that every PR contains all the information needed to support an effective and efficient software review.

Every PR must be reviewed and approved by at least three other team members. The reviewers must verify the PR's source code meets the project's software quality standards. To streamline the review process, reviewers shall use the included [pull request review template](pull_request_review_template.md) document. 

## Code Style Verification

The included `.clang-format` file is the configuration file for the `clang-format` tool. This tool may be used to enforce a C++ source code style. The file included here is based on the Mozilla coding style for C++. For instructions on how you may automatically check and/or format your source code, see the [code style](code_style.md) document.  
This repository follows the Mozilla C++ coding standard guide configured in `.clang-format`  

