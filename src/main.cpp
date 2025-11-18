#include <iostream>
#include "db.h"
#include "employee.h"
#include <limits>
#include <string>

void addEmployeeMenu() {
    std::string name;
    int age;

    std::cout << "Enter Name: ";
    std::getline(std::cin, name);

    std::cout << "Enter Age: ";
    while (!(std::cin >> age)) {
        std::cout << "Invalid input. Enter a valid age: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (insertEmployeeIntoDB(name, age)) {
        std::cout << "Employee added successfully.\n";
    } else {
        std::cout << "Failed to add employee.\n";
    }
}

void viewEmployeesMenu() {
    viewEmployeesFromDB();
}

void updateEmployeeMenu() {
    int id, age;
    std::string name;

    std::cout << "Enter Employee ID to update: ";
    while (!(std::cin >> id)) {
        std::cout << "Invalid input. Enter a valid ID: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << "Enter new Name: ";
    std::getline(std::cin, name);

    std::cout << "Enter new Age: ";
    while (!(std::cin >> age)) {
        std::cout << "Invalid input. Enter a valid age: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (updateEmployeeInDB(id, name, age)) {
        std::cout << "Employee updated successfully.\n";
    } else {
        std::cout << "Failed to update employee.\n";
    }
}

void deleteEmployeeMenu() {
    int id;
    std::cout << "Enter Employee ID to delete: ";
    while (!(std::cin >> id)) {
        std::cout << "Invalid input. Enter a valid ID: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (deleteEmployeeFromDB(id)) {
        std::cout << "Employee deleted successfully.\n";
    } else {
        std::cout << "Failed to delete employee.\n";
    }
}

void deleteAllEmployeesMenu() {
    if (deleteAllEmployeesFromDB()) {
        // Message is already printed inside deleteAllEmployeesFromDB
    } else {
        std::cout << "Failed to delete all employees.\n";
    }
}

int main() {
    if(!initDB()) {
        std::cerr << "Failed to initialize database.\n";
        return 1;
    }

    int choice = 0;

    while (true) {
        std::cout << "\n===== Employee Management System =====\n";
        std::cout << "1. Add Employee\n";
        std::cout << "2. View Employees\n";
        std::cout << "3. Update Employee\n";
        std::cout << "4. Delete Employee\n";
        std::cout << "5. Delete All Employees\n";
        std::cout << "6. Exit\n";
        std::cout << "Choose: ";

        if (!(std::cin >> choice)) {
            std::cout << "Invalid input. Please enter a number between 1-6.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch(choice) {
            case 1:
                addEmployeeMenu();
                break;
            case 2:
                viewEmployeesMenu();
                break;
            case 3:
                updateEmployeeMenu();
                break;
            case 4:
                deleteEmployeeMenu();
                break;
            case 5:
                deleteAllEmployeesMenu();
                break;
            case 6:
                std::cout << "Exiting...\n";
                return 0;
            default:
                std::cout << "Invalid choice, try again.\n";
        }
    }

    return 0;
}
