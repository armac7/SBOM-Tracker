#ifndef LOG_H
#define LOG_H
#include <string>
// FILE SHOULD FOLLOW THE FOLLOWING STRUCTURE
// logID, userID, timestamp, actionType, affectedEntry
// comma separated for all the files,
// TODO: fix bug where file cursor throws out of bound exception errors if file
// is empty.

class eventLog
{

  private:
    std::string logID;
    std::string userID;
    std::string timeStamp;
    std::string actionType;
    std::string affectedEntry;

  public:
    // methods: setter functions
    // description: setter functions to set userID, actionType, and
    // affectedEntry attributes that allows there to be one global log object
    //				as to stick to the original plans of having one
    // log object instead of multiple. this just overwrites the existing
    //              attributes to be used to update logs properly without having
    //              to instantiate a new log object.
    // input: string userID, string actionType, string affectedEntry
    // output: N/A
    // returns: N/A
    void setUserID(std::string userID);

    void setActionType(std::string actionType);

    void setAffectedEntry(std::string affectedEntry);

    // explicitly declare the deletion of the default constructor since the only
    // constructor that should be invoked is the overloaded one below.
    eventLog() = delete;

    // overloaded constructor that takes in userID, actionType, and
    // affectedEntry that is then assigned to log to represent a log being
    // added. README: this is under the impression that there is multiple log
    // objects, I understand that I originally said that there shouldn't be
    // multiple log objects,
    //		   but I wrote this based off our pseudocode in the design
    // document. For the time being, this is fine but I will have to come back
    // to refactor this, or 		   just instantiate new log objects
    // everytime.
    eventLog(std::string userID,
             std::string actionType,
             std::string affectedEntry);

    // Function: recordLogs()
    // Description: A write function that writes to a log file that will be
    // called following anytime a software bill of materials/ project is
    // created, deleted, or edited. Input: N/A Output: N/A returns: integer
    // representing if the file is empty or not; -1 for error,
    //			0 for empty, 1 for non-empty
    void recordLogs();

    // method: getLogs()
    // description: A read function that reads the log file to display to the
    // user. input: userID, if userID is 0 then access is denied, if userID is 1
    // representing
    //		  an administrator account, then the logs will be displayed
    // output: access granted if user is admin, access denied if user is not an
    // admin. return: N/A
    void getLogs(std::string uID);
};

#endif
