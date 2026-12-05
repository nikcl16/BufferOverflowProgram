/*********************************************************************************************
 * Project:		Buffer Overflow Program
 * File Name:	database.cpp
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

#include <iostream>
#include <stdexcept> // std::runtime_error
#include "database.h"

/// <summary>
/// Constructor: runs when a Database object is created
/// </summary>
/// <param name="path">Path to database file location</param>
Database::Database(const std::string& path) {
	// Check if the database can be opened
	if (sqlite3_open(path.c_str(), &db_) != SQLITE_OK) {
		std::string msg = sqlite3_errmsg(db_);
		sqlite3_close(db_);
		// Reset the pointer
		db_ = nullptr;
		throw std::runtime_error("Cannot open database: " + msg);
	}
}

/// <summary>
/// Destructor: runs when a Database object is destroyed
/// </summary>
Database::~Database() {
	// Close the connection only if it was successfully opened
	if (db_) {
		sqlite3_close(db_);
	}
}

/// <summary>
/// Executes a SQL command
/// </summary>
/// <param name="sql">SQL command</param>
void Database::exec(const std::string& sql) {
	// Holder for error message if something goes wrong
	char* err = nullptr;

	// Check if the command was successfully executed
	if (sqlite3_exec(db_, sql.c_str(), callback, nullptr, &err) != SQLITE_OK) {
		std::string msg = err ? err : "unknown error";
		// Free error text after use
		sqlite3_free(err);
		throw std::runtime_error(msg);
	}
}

/// <summary>
/// Creates a prepared insert statement
/// </summary>
/// <param name="user_input">User-inputted string</param>
/// <param name="too_long">True/false value indicating if the input was too long</param>
/// <param name="input_error">True/false value indicating if an input error occurred</param>
/// <param name="copy_error">True/false value indicating if a copy error occurred</param>
void Database::insertResult(const std::string& user_input, int too_long, int input_error, int copy_error) {
	const char* sql = "INSERT INTO results (user_input, too_long, input_error, copy_error) VALUES (?, ?, ?, ?);";
	sqlite3_stmt* stmt = nullptr;

	if (sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr) != SQLITE_OK) {
		throw std::runtime_error(sqlite3_errmsg(db_));
	}

	// Bind each value to its placeholder (1-based index)
	sqlite3_bind_text(stmt, 1, user_input.c_str(), -1, SQLITE_TRANSIENT);
	sqlite3_bind_int(stmt, 2, too_long);
	sqlite3_bind_int(stmt, 3, input_error);
	sqlite3_bind_int(stmt, 4, copy_error);

	int rc = sqlite3_step(stmt);
	// Free the prepared statement
	sqlite3_finalize(stmt);

	if (rc != SQLITE_DONE) {
		throw std::runtime_error(sqlite3_errmsg(db_));
	}
}

// Adapted from the GeeksforGeeks article by Giovanni Dezio and Vittorio Triassi, https://www.geeksforgeeks.org/cpp/sql-using-c-c-and-sqlite/, accessed 2026-11-27

/// <summary>
/// Callback function for outputting table data
/// </summary>
/// <param name="data">Context pointer</param>
/// <param name="argc">Number of columns in table</param>
/// <param name="argv">Row data</param>
/// <param name="azColName">Column names</param>
/// <returns></returns>
int Database::callback(void* data, int argc, char** argv, char** azColName) {
	int i;
	//fprintf(stderr, "%s: ", (const char*)data);

	for (i = 0; i < argc; i++) {
		printf("%s = %s\n", azColName[i], argv[i] ? argv[i] : "NULL");
	}

	printf("\n");
	return 0;
}