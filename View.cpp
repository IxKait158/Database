#include "View.h"

void View::show_menu() {
    std::cout << "Menu: " << std::endl;
    std::cout << "1. Show data" << std::endl;
    std::cout << "2. Add data" << std::endl;
    std::cout << "3. Update data" << std::endl;
    std::cout << "4. Delete data" << std::endl;
    std::cout << "5. Generate data" << std::endl;
    std::cout << "6. Find data by 3 queries" << std::endl;
    std::cout << "7. Exit" << std::endl;
}

void View::find_menu() {
    std::cout << "\nChoose query: " << std::endl;
    std::cout << "1. Find projects managed by a supervisor" << std::endl;
    std::cout << "2. Find students who started participating in the project by date" << std::endl;
    std::cout << "3. Find students and projects by participation ID" << std::endl;
}

int View::get_user_choise() {
    int choice;
    std::cout << "Enter your choice: ";
    std::cin >> choice;
    return choice;
}

std::string View::get_table_name() {
    std::string table;
    std::cout << "Enter table name: ";
    std::cin >> table;
    return table;
}

std::string View::get_values() {
    std::string values;
    std::cout << "Enter values (through coma): ";
    std::cin.ignore();
    std::getline(std::cin, values);
    return values;
}

int View::get_id() {
    int id;
    std::cout << "Enter ID: ";
    std::cin >> id;
    return id;
}

int View::get_num() {
    int num;
    std::cout << "Enter the number of random numbers: ";
    std::cin >> num;
    return num;
}

std::string View::get_cond() {
    std::string cond;
    std::cout << "Enter data search conditions: ";
    std::cin.ignore();
    std::getline(std::cin, cond);
    return cond;
}