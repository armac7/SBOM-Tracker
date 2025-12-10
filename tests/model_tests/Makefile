COMPONENTS=../../src/model
CXXFLAGS=-Wall -I/usr/local/include -I${.CURDIR}/${COMPONENTS}
LDFLAGS=-L/usr/local/lib -lgtest -lgtest_main

SRC_FILES=SBOM.cpp admin.cpp log.cpp project.cpp user.cpp
OBJ_FILES=${SRC_FILES:S/.cpp$/.o/g}

SRC_TEST=main.cpp test_sbom.cpp test_project.cpp test_user_admin.cpp test_log.cpp
OBJ_TESTS=${SRC_TEST:S/.cpp$/.o/g}

TARGET = run_tests
.PHONY: all clean

# Default target
all: $(TARGET)
	@mkdir -p model
	./$(TARGET)
	@rm -rf model
# Link the test executable
$(TARGET): $(OBJ_FILES) $(OBJ_TESTS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJ_FILES) $(OBJ_TESTS) $(LDFLAGS)

clean:
	@rm -f $(TARGET) ${OBJ_FILES} ${OBJ_TESTS}
	@rm -rf model

# DO NOT DELETE

SBOM.o: $(COMPONENTS)/SBOM.cpp
admin.o: $(COMPONENTS)/admin.cpp
log.o: $(COMPONENTS)/log.cpp
project.o: $(COMPONENTS)/project.cpp
user.o: $(COMPONENTS)/user.cpp
