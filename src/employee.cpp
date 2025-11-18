#include <iostream>
#include <string>
#include "employee.h"
#include "db.h"
#include <limits>

void addEmployee() {
    std::string name;
    int age;

    std::cout << "Enter Name: ";
    std::getline(std::cin, name);

    std::cout << "Enter Age: ";
    std::cin >> age;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if(insertEmployeeIntoDB(name, age)) {
        std::cout << "Employee added successfully.\n";
    } else {
        std::cout << "Failed to add employee.\n";
    }
}

void viewEmployees() {
    viewEmployeesFromDB();
}

void updateEmployee() {
    int id, age;
    std::string name;

    std::cout << "Enter Employee ID to update: ";
    std::cin >> id;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << "Enter new Name: ";
    std::getline(std::cin, name);

    std::cout << "Enter new Age: ";
    std::cin >> age;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if(updateEmployeeInDB(id, name, age)) {
        std::cout << "Employee updated successfully.\n";
    } else {
        std::cout << "Failed to update employee.\n";
    }
}

void deleteEmployee() {
    int id;
    std::cout << "Enter Employee ID to delete: ";
    std::cin >> id;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if(deleteEmployeeFromDB(id)) {
        std::cout << "Employee deleted successfully.\n";
    } else {
        std::cout << "Failed to delete employee.\n";
    }
}

void deleteAllEmployees() {
    const char* query = "DELETE FROM employees;";

    char* errMsg = nullptr;
    int rc = sqlite3_exec(db, query, nullptr, nullptr, &errMsg); // use sqlite3_exec directly

    if (rc == SQLITE_OK) {
        std::cout << "All employees deleted successfully.\n";
    } else {
        std::cerr << "Failed to delete employees: " << errMsg << "\n";
        sqlite3_free(errMsg);
    }
}