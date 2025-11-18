#ifndef DB_H
#define DB_H

#include <sqlite3.h>
#include <string>

// Global database handle
extern sqlite3* db;

// Initialize the database
bool initDB();

// Employee operations
bool insertEmployeeIntoDB(const std::string &name, int age);
bool viewEmployeesFromDB();
bool updateEmployeeInDB(int id, const std::string &name, int age);
bool deleteEmployeeFromDB(int id);
bool deleteAllEmployeesFromDB(); // New function to delete all employees

#endif
