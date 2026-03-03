#pragma once
#include <iostream>
#include <string>

class View {
public:
    void show_menu();
    void find_menu();
    int get_user_choise();
    std::string get_table_name();
    std::string get_values();
    int get_id();
    int get_num();

    std::string get_cond();
};