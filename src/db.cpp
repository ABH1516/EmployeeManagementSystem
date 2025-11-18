#include "db.h"
#include <iostream>

sqlite3 *db;

bool initDB() {
    int rc = sqlite3_open("employee.db", &db);
    if(rc) {
        std::cerr << "Can't open database: " << sqlite3_errmsg(db) << "\n";
        return false;
    }

    const char *sql = "CREATE TABLE IF NOT EXISTS employees("
                      "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                      "name TEXT NOT NULL,"
                      "age INTEGER NOT NULL);";
    char *errMsg = nullptr;
    rc = sqlite3_exec(db, sql, 0, 0, &errMsg);
    if(rc != SQLITE_OK) {
        std::cerr << "SQL error: " << errMsg << "\n";
        sqlite3_free(errMsg);
        return false;
    }

    return true;
}

bool insertEmployeeIntoDB(const std::string &name, int age) {
    std::string sql = "INSERT INTO employees(name, age) VALUES('" + name + "', " + std::to_string(age) + ");";
    char *errMsg = nullptr;
    int rc = sqlite3_exec(db, sql.c_str(), 0, 0, &errMsg);
    if(rc != SQLITE_OK) {
        std::cerr << "SQL error: " << errMsg << "\n";
        sqlite3_free(errMsg);
        return false;
    }
    return true;
}

bool viewEmployeesFromDB() {
    const char *sql = "SELECT * FROM employees;";
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    if(rc != SQLITE_OK) {
        std::cerr << "Failed to fetch data\n";
        return false;
    }

    std::cout << "\nID\tName\tAge\n";
    std::cout << "---------------------\n";
    while(sqlite3_step(stmt) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        const unsigned char *name = sqlite3_column_text(stmt, 1);
        int age = sqlite3_column_int(stmt, 2);
        std::cout << id << "\t" << name << "\t" << age << "\n";
    }
    sqlite3_finalize(stmt);
    return true;
}

bool updateEmployeeInDB(int id, const std::string &name, int age) {
    std::string sql = "UPDATE employees SET name='" + name + "', age=" + std::to_string(age) +
                      " WHERE id=" + std::to_string(id) + ";";
    char *errMsg = nullptr;
    int rc = sqlite3_exec(db, sql.c_str(), 0, 0, &errMsg);
    if(rc != SQLITE_OK) {
        std::cerr << "SQL error: " << errMsg << "\n";
        sqlite3_free(errMsg);
        return false;
    }
    return true;
}

bool deleteEmployeeFromDB(int id) {
    std::string sql = "DELETE FROM employees WHERE id=" + std::to_string(id) + ";";
    char *errMsg = nullptr;
    int rc = sqlite3_exec(db, sql.c_str(), 0, 0, &errMsg);
    if(rc != SQLITE_OK) {
        std::cerr << "SQL error: " << errMsg << "\n";
        sqlite3_free(errMsg);
        return false;
    }
    return true;
}

bool deleteAllEmployeesFromDB() {
    const char *sql = "DELETE FROM employees;";
    char *errMsg = nullptr;
    int rc = sqlite3_exec(db, sql, 0, 0, &errMsg);
    if(rc != SQLITE_OK) {
        std::cerr << "SQL error while deleting all employees: " << errMsg << "\n";
        sqlite3_free(errMsg);
        return false;
    }
    std::cout << "All employees deleted successfully.\n";
    return true;
}
