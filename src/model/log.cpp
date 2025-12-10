// log.h log class definitions
// dakota howard 11/15/25
#include "log.h"
#include <chrono>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

std::mutex logMutex;

eventLog::eventLog(std::string userID,
                   std::string actionType,
                   std::string affectedEntry)
{
    this->userID = userID;
    this->actionType = actionType;
    this->affectedEntry = affectedEntry;
}

// methods: setter functions
// description: setter functions to set userID, actionType, and affectedEntry
// attributes that allows there to be one global log object
//				as to stick to the original plans of having one
// log object instead of multiple. this just overwrites the existing
//              attributes to be used to update logs properly without having to
//              instantiate a new log object.
// input: string userID, string actionType, string affectedEntry
// output: N/A
// returns: N/A
void
eventLog::setUserID(std::string userID)
{
    this->userID = userID;
}

void
eventLog::setActionType(std::string actionType)
{
    this->actionType = actionType;
}

void
eventLog::setAffectedEntry(std::string affectedEntry)
{
    this->affectedEntry = affectedEntry;
}

// Function: recordLogs()
// Description: A write function that writes to a log file that will be called
// following anytime a software bill of materials/ project is created, deleted,
// or edited. Input: N/A Output: N/A returns: integer representing if the file
void
eventLog::recordLogs()
{

	std::lock_guard<std::mutex> logLock(logMutex);
    // open input file in read mode only.
    std::ifstream infile("logs.txt", std::ios::in);

    // open output file in append mode, as to not overwrite existing log
    // entries.
    std::ofstream outfile("logs.txt", std::ios::app);

    // error handling if the files cannot be opened.
    if (! infile || ! outfile) {
        std::cout << "Error opening file/ File does not exist" << std::endl;
    } else {
        // if file is empty, initialize it with log 1.
        if (infile.peek() == std::ifstream::traits_type::eof()) {

            std::time_t now = std::time(nullptr);
            std::tm* time_ptr = std::localtime(&now);
            std::ostringstream time_stream;
            time_stream << std::put_time(time_ptr, "%Y-%m-%d %H:%M:%S");

            // state that this is logID 1 because the file was empty. sent to
            // the log text file.
            outfile << "001," << userID << "," << time_stream.str() << ","
                    << this->actionType << "," << affectedEntry << "\n";
        } else {

            // this section is responsible for getting the last line in the file
            // to compared logIDs so that it can properly increment the ID based
            // on the last log's ID.
            std::string line;
            std::string lastLine;
            std::string lastPortion;
            while (std::getline(infile, line)) {
                // testing purposes
                // std::cout << line << std::endl;

                // assign portion with a substring of the line, starting at 0
                // characters into the line and storing 3 characters into
                // portion. this represents the three digit logID.
                std::string portion = line.substr(0, 3);

                // testing purposes
                // std::cout << "portion is " << portion << std::endl;

                // update last line and last portion or "logID" to do later
                // manipulations with.
                lastLine = line;
                lastPortion = portion;
            }

            // cast the logID into an integer to perform arithemetic
            // incrementing.
            int int_id = std::stoi(lastPortion);
            int_id += 1;

            // this fixes the issue with when integers wrap to the next digit
            // up, i.e. 0-9 then to 10 would beforehand not wrap properly into
            // three digits. creates stringstream and then fills empty digits
            // with zeroes to achieve three digit logID for formatting.
            std::ostringstream oss;
            oss << std::setw(3) << std::setfill('0') << int_id;
            std::string formattedString = oss.str();

            // testing purposes
            // std::cout << "id is " << int_id << std::endl;

            // represents the current system time to properly log the timestamp.
            std::time_t now = std::time(nullptr);
            std::tm* time_ptr = std::localtime(&now);
            std::ostringstream time_stream;
            time_stream << std::put_time(time_ptr, "%Y-%m-%d %H:%M:%S");

            outfile << formattedString << "," << userID << ","
                    << time_stream.str() << "," << this->actionType << ","
                    << affectedEntry << "\n";
        }
    }

    // close files to ensure no undefined end of file behavior.
    infile.close();
    outfile.close();
}

// method: getLogs()
// description: A read function that reads the log file to display to the user.
// input: userID, if userID is 0 then access is denied, if userID is 1
// representing
//		  an administrator account, then the logs will be displayed
// output: access granted if user is admin, access denied if user is not an
// admin. return: N/A
void
eventLog::getLogs(std::string uID)
{
    std::ifstream infile("logs.txt");
    std::string line;

    // convert string userID (based on pseudocode) to an integer to check if the
    // user is an admin. if user is admin, indicated by privilege level 1, then
    // allow access to view logs.
    if (std::stoi(uID) == 1) {
        std::cout << "access granted, displaying logs." << std::endl;
        while (std::getline(infile, line)) {
            std::cout << line << std::endl;
        }
    } else {
        std::cout << "access denied, administrator action only." << std::endl;
    }
    infile.close();
}
