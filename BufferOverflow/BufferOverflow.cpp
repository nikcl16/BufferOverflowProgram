/*********************************************************************************************
 * Project:		Buffer Overflow Program
 * File Name:	BufferOverflow.cpp
 * Author:		Nikki Buffington
 * Date:		December 2nd, 2026
 * Course:		CS 499 Computer Science Capstone
 * 
 * Description:
 * A console-based application that validates user input to prevent buffer overflow.  The
 * program receives input, checks its validity, and stores its data in a SQLite table.
 * 
 * Skills:
 * C++, SQL, Input Validation, Secure Coding, Database Management
 *********************************************************************************************/

#include <string>
#include <iostream>
#include <cstring>	// strncpy_s()
#include <cstdio> // getchar()
#include "database.h"

/// <summary>
/// Prints the result of user input.
/// </summary>
/// <param name="user_input">Pointer to the user input char array</param>
/// <param name="TOO_LONG">Status indicating if the input was too long</param>
/// <param name="INPUT_ERROR">Status indicating if an input error occurred</param>
/// <param name="COPY_ERROR">Status indicating if a copy error occurred</param>
void displayResult(const char user_input[], const bool TOO_LONG, const bool INPUT_ERROR, const bool COPY_ERROR) {
	std::cout << "==============" << std::endl;
	std::cout << "You entered: " << user_input << std::endl;

	std::cout << "TOO_LONG: " << std::boolalpha << TOO_LONG << std::endl;

	std::cout << "INPUT_ERROR: " << std::boolalpha << INPUT_ERROR << std::endl;

	std::cout << "COPY_ERROR: " << std::boolalpha << COPY_ERROR << std::endl;

	std::cout << "Status: ";
	if (TOO_LONG) {
		std::cout << "truncated" << std::endl;
	}
	else {
		std::cout << "accepted" << std::endl;
	}

	std::cout << "==============" << std::endl;
}

/// <summary>
/// Reads user input after validating the size
/// </summary>
/// <param name="user_input">Pointer to the user input char array</param>
/// <param name="INPUT_CAPACITY">Maximum capacity for user input</param>
bool readBoundedLine(char user_input[], const std::size_t INPUT_CAPACITY, Database& db) {
	bool TOO_LONG = false;
	bool INPUT_ERROR = false;
	bool COPY_ERROR = false;

	std::cout << "Enter a string: ";

	// Temporary string holder
	std::string temp;

	// Check if an input error occurs
	if(!(std::cin >> temp))
	{
		std::cerr << "Input could not be read." << std::endl;
		INPUT_ERROR = true;
		user_input[0] = '\0';
		return false;
	}
	
	// Check if input is greater than maximum capacity
	if (temp.size() >= INPUT_CAPACITY)
	{
		std::cout << "Too much data entered.  Input truncated." << std::endl;
		TOO_LONG = true;
	}

	// Check for error while copying temp string to user_input, leaving one slot for null terminator
	errno_t err = strncpy_s(user_input, INPUT_CAPACITY, temp.c_str(), INPUT_CAPACITY - 1);
	if (err != 0) {
		std::cerr << "Copy failed." << std::endl;
		COPY_ERROR = true;
		user_input[0] = '\0';
		return false;
	}

	// Manually write null terminator in last slot of buffer
	user_input[INPUT_CAPACITY - 1] = '\0';

	// Clear stream buffer so it is not used as next input
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

	// Record results in table
	try {
		db.insertResult(user_input,
			static_cast<int>(TOO_LONG),
			static_cast<int>(INPUT_ERROR),
			static_cast<int>(COPY_ERROR));
	}
	catch (const std::exception& e) {
		std::cerr << "Error: " << e.what() << std::endl;
		return 1;
	}

	// Call display function to print result
	displayResult(user_input, TOO_LONG, INPUT_ERROR, COPY_ERROR);
	return true;
}

int main()
{
	constexpr std::size_t INPUT_CAPACITY = 20;
	const std::string account_number = "CharlieBrown42";

	char user_input[INPUT_CAPACITY];
	char exit_status = 'y';

	Database db("results.db");

	// Create a table if it doesn't already exist
	try {
		db.exec("CREATE TABLE IF NOT EXISTS results ("
						"id			 INTEGER PRIMARY KEY, "
						"user_input	 TEXT		NOT NULL, "
						"too_long	 INTEGER	NOT NULL, "
						"input_error INTEGER	NOT NULL, "
						"copy_error	 INTEGER	NOT NULL, "
						"timestamp	 TEXT		NOT NULL DEFAULT CURRENT_TIMESTAMP);"
		);
	}
	// Catch errors
	catch (const std::exception& e) {
		std::cerr << "Error: " << e.what() << std::endl;
		return 1;
	}

	std::cout << "---------- Buffer Overflow Program ----------" << std::endl;
	std::cout << "Account Number = " << account_number << std::endl;

	while (exit_status == 'y') {
		// Call function to read user input, which calls result display function
		if (!readBoundedLine(user_input, INPUT_CAPACITY, db)) {
			std::cerr << "Exiting due to input failure." << std::endl;
			break;
		}

		std::cout << "Try again? (y/n)" << std::endl;
		if (!(std::cin >> exit_status)) {
			break;
		}

		// Clear stream buffer so it is not used as next input
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

		// Input validation
		while (exit_status != 'y' && exit_status != 'n') {
			std::cout << "Invalid input. Retry (y/n): ";

			if (!(std::cin >> exit_status)) {
				exit_status = 'n';
				break;
			}

			// Clear stream buffer so it is not used as next input
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		}
	}

	// Print current state of database
	std::cout << "---------- Database Info ----------" << std::endl;

	try {
		db.exec("SELECT * FROM results;");
		// Uncomment the following line to clear the table contents
		//db.exec("DELETE FROM results");
	}
	// Catch errors
	catch (const std::exception& e) {
		std::cerr << "Error: " << e.what() << std::endl;
		return 1;
	}
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu
