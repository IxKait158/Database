#pragma one 
#include <iostream>
#include <libpq-fe.h>
#include <string>
#include <vector>
#include <sstream>
#include <chrono>

class Model {
public:
    Model(const std::string& conninfo);
    ~Model();

    std::chrono::milliseconds get_duration() const;
    bool validate_input(const std::string& input, const std::string& type);
    PGresult* execute_query(const std::string& query);

    PGresult* read_table(const std::string& table_name);
    bool insert_data(const std::string& table_name, const std::string& values);
    bool update_data(const std::string& table_name, const std::string& values, int id);
    bool delete_data(const std::string& table_name, int id);
    bool generate_data(const std::string& table_name, int amount);

    PGresult* search_data(std::string input, int num);

private:
    PGconn* conn;
    std::chrono::milliseconds duration;

    std::vector<std::string> split_string(const std::string& input);
};