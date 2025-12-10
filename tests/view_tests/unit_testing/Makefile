# Combined Makefile for All View GUI Tests
# Location: test/view_test/Makefile

CXX = c++
CXXFLAGS = -std=c++17 -Wall -Wextra -g

# Wt includes and libraries
WT_INCLUDE = /usr/local/include
WT_LIB = /usr/local/lib
GTEST_INCLUDE = /usr/local/include
GTEST_LIB = /usr/local/lib

INCLUDES = -I../../src -I../../src/view -I../../src/model \
           -I$(WT_INCLUDE) -I$(GTEST_INCLUDE)

# Use explicit full paths to avoid linking conflicts
LDFLAGS = -L$(GTEST_LIB) \
          $(WT_LIB)/libwt.so \
          $(WT_LIB)/libwttest.so \
          -lgtest -lpthread \
          -Wl,-rpath,$(WT_LIB)

# Single executable for all tests
TARGET = ViewTests

# All test source files (without main functions)
TEST_SOURCES = AddUserView_test.cpp \
               AdminUserView_test.cpp \
               ProjectDashboardView_test.cpp \
               SBOMEntryListView_test.cpp \
               AddSBOMView_test.cpp \
               LoginView_test.cpp \
               AddProjectView_test.cpp \
               AdminLogView_test.cpp

# Main test runner
MAIN_SOURCE = main.cpp

# Common model and view files
COMMON_SOURCES = ../../src/view/Session.cpp \
                 ../../src/view/AddUserView.cpp \
                 ../../src/view/AdminUserView.cpp \
                 ../../src/view/ProjectDashboardView.cpp \
                 ../../src/view/LoginView.cpp \
                 ../../src/view/AddProjectView.cpp \
                 ../../src/view/SBOMEntryListView.cpp \
                 ../../src/view/AddSBOMView.cpp \
                 ../../src/view/AdminLogView.cpp \
                 ../../src/model/admin.cpp \
                 ../../src/model/user.cpp \
                 ../../src/model/log.cpp \
                 ../../src/model/SBOM.cpp \
                 ../../src/model/project.cpp \
                 ../../src/model/Authentication.cpp

# All sources combined
ALL_SOURCES = $(MAIN_SOURCE) $(TEST_SOURCES) $(COMMON_SOURCES)

# Default target
all: $(TARGET)
	@echo "=========================================="
	@echo "View GUI Tests Built Successfully!"
	@echo "Run tests with: ./$(TARGET)"
	@echo "=========================================="

# Build the test executable
$(TARGET): $(ALL_SOURCES)
	@echo "Compiling all view GUI tests..."
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(ALL_SOURCES) -o $(TARGET) $(LDFLAGS)
	@echo "$(TARGET) built successfully"

# Run all tests
test: $(TARGET)
	@echo "=========================================="
	@echo "Running All View GUI Tests..."
	@echo "=========================================="
	./$(TARGET)
	@echo "=========================================="

# Clean
clean:
	@echo "Cleaning..."
	rm -f $(TARGET) *.o
	@echo "Clean complete!"

# Rebuild
rebuild: clean all

# List all tests
list-tests: $(TARGET)
	./$(TARGET) --gtest_list_tests

# Run specific test filter
test-filter: $(TARGET)
	@if [ -z "$(FILTER)" ]; then \
		echo "Usage: make test-filter FILTER='TestName'"; \
		echo "Example: make test-filter FILTER='AddUserViewGUI.*'"; \
		echo "Example: make test-filter FILTER='AdminUserViewGUI.*'"; \
		echo "Example: make test-filter FILTER='ProjectDashboardViewGUI.*'"; \
		echo "Example: make test-filter FILTER='SBOMEntryListViewGUI.*'"; \
		echo "Example: make test-filter FILTER='AddSBOMViewGUI.*'"; \
		echo "Example: make test-filter FILTER='LoginViewGUI.*'"; \
		echo "Example: make test-filter FILTER='AddProjectViewGUI.*'"; \
		echo "Example: make test-filter FILTER='AdminLogViewGUI.*'"; \
	else \
		./$(TARGET) --gtest_filter=$(FILTER); \
	fi

# Help
help:
	@echo "Available targets:"
	@echo "  all          - Build test executable (default)"
	@echo "  test         - Run all tests"
	@echo "  test-filter  - Run specific tests (use FILTER='TestName')"
	@echo "  list-tests   - List all available tests"
	@echo "  clean        - Remove built executable"
	@echo "  rebuild      - Clean and rebuild"
	@echo "  help         - Show this help message"
	@echo ""
	@echo "Test Filter Examples:"
	@echo "  make test-filter FILTER='AddUserViewGUI.*'"
	@echo "  make test-filter FILTER='AdminUserViewGUI.*'"
	@echo "  make test-filter FILTER='ProjectDashboardViewGUI.*'"
	@echo "  make test-filter FILTER='SBOMEntryListViewGUI.*'"
	@echo "  make test-filter FILTER='AddSBOMViewGUI.*'"
	@echo "  make test-filter FILTER='LoginViewGUI.*'"
	@echo "  make test-filter FILTER='AddProjectViewGUI.*'"
	@echo "  make test-filter FILTER='AdminLogViewGUI.*'"
	@echo "  make test-filter FILTER='*Basic*'"
	@echo "  make test-filter FILTER='*Table*'"

.PHONY: all test clean rebuild list-tests test-filter help

