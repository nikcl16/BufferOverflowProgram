/*********************************************************************************************
 * Project:		Buffer Overflow Program
 * File Name:	database.h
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

#pragma once
#include "sqlite3.h"
#include <string>

/// <summary>
/// Wraps a SQLite connection in a C++ class
/// </summary>
class Database {
public:
	// Opens the database file at 'path', creating it if it doesn't exist
	explicit Database(const std::string& path);
	// Closes the database connection automatically after use
	~Database();

	// Prevents two objects from owning the same connection handle
	Database(const Database&) = delete;
	Database& operator=(const Database&) = delete;

	void exec(const std::string& sql);
	void insertResult(const std::string& user_input, int too_long, int input_error, int copy_error);
	// Adapted from the GeeksforGeeks article of Giovanni Dezio and Vittorio Triassi, https://www.geeksforgeeks.org/cpp/sql-using-c-c-and-sqlite/, accessed 2026-11-27
	static int callback(void* data, int argc, char** argv, char** azColName);
private:
	sqlite3* db_ = nullptr;
};