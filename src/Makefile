# Makefile for SBOM webpage

CXX = c++
CXXFLAGS = -Wall -Wno-inconsistent-missing-override -std=c++17 \
	-I/usr/local/include -I/usr/local/include/wt -I./model -I./view
LDFLAGS = -L/usr/local/lib -lwt -lwthttp

OBJS = main.o \
       view/LoginView.o \
       view/ProjectDashboardView.o \
       view/SBOMEntryListView.o \
	   view/AdminUserView.o \
	   view/AdminLogView.o \
	   view/AdminAddUserView.o \
	   view/AddSBOMView.o \
	   view/AddProjectView.o \
	   view/AddUserView.o \
	   view/Session.o \
	   model/admin.o \
	   model/user.o \
	   model/SBOM.o \
	   model/project.o \
	   model/log.o \
       model/Authentication.o

.PHONY: all clean start stop

all: sbom_app

sbom_app: $(OBJS)
	$(CXX) -o sbom_app $(OBJS) $(LDFLAGS)

# Compilation rules
main.o: main.cpp view/LoginView.h model/Authentication.h
	$(CXX) $(CXXFLAGS) -c main.cpp -o main.o

view/LoginView.o: view/LoginView.cpp view/LoginView.h model/Authentication.h
	$(CXX) $(CXXFLAGS) -c view/LoginView.cpp -o view/LoginView.o

view/ProjectDashboardView.o: view/ProjectDashboardView.cpp view/ProjectDashboardView.h
	$(CXX) $(CXXFLAGS) -c view/ProjectDashboardView.cpp -o view/ProjectDashboardView.o

view/SBOMEntryListView.o: view/SBOMEntryListView.cpp view/SBOMEntryListView.h
	$(CXX) $(CXXFLAGS) -c view/SBOMEntryListView.cpp -o view/SBOMEntryListView.o

view/AdminUserView.o: view/AdminUserView.cpp view/AdminUserView.h
	$(CXX) $(CXXFLAGS) -c view/AdminUserView.cpp -o view/AdminUserView.o
	
view/AddSBOMView.o: view/AddSBOMView.cpp view/AddSBOMView.h
	$(CXX) $(CXXFLAGS) -c view/AddSBOMView.cpp -o view/AddSBOMView.o
	
view/AdminLogView.o: view/AdminLogView.cpp view/AdminLogView.h
	$(CXX) $(CXXFLAGS) -c view/AdminLogView.cpp -o view/AdminLogView.o

view/AdminAddUserView.o: view/AdminAddUserView.cpp view/AdminAddUserView.h
	$(CXX) $(CXXFLAGS) -c view/AdminAddUserView.cpp -o view/AdminAddUserView.o

view/AddProjectView.o: view/AddProjectView.cpp view/AddProjectView.h
	$(CXX) $(CXXFLAGS) -c view/AddProjectView.cpp -o view/AddProjectView.o

view/AddUserView.o: view/AddUserView.cpp view/AddUserView.h
	$(CXX) $(CXXFLAGS) -c view/AddUserView.cpp -o view/AddUserView.o

view/Session.o: view/Session.cpp view/Session.h
	$(CXX) $(CXXFLAGS) -c view/Session.cpp -o view/Session.o

model/admin.o: model/admin.cpp model/admin.h
	$(CXX) $(CXXFLAGS) -c model/admin.cpp -o model/admin.o

model/user.o: model/user.cpp model/user.h
	$(CXX) $(CXXFLAGS) -c model/user.cpp -o model/user.o

model/SBOM.o: model/SBOM.cpp model/SBOM.h
	$(CXX) $(CXXFLAGS) -c model/SBOM.cpp -o model/SBOM.o
	
model/project.o: model/project.cpp model/project.h
	$(CXX) $(CXXFLAGS) -c model/project.cpp -o model/project.o

model/log.o: model/log.cpp model/log.h
	$(CXX) $(CXXFLAGS) -c model/log.cpp -o model/log.o

model/Authentication.o: model/Authentication.cpp model/Authentication.h
	$(CXX) $(CXXFLAGS) -c model/Authentication.cpp -o model/Authentication.o

clean:
	rm -f sbom_app main.o view/*.o model/*.o

start: sbom_app
	./sbom_app --docroot . --http-address 0.0.0.0 --http-port 8098 &

stop:
	pkill sbom_app


