#include "Model.h"

Model::Model(const std::string& conninfo) {
    conn = PQconnectdb(conninfo.c_str());
    if (PQstatus(conn) != CONNECTION_OK) {
        std::cerr << "Connection to database failed: " << PQerrorMessage(conn) << std::endl;
        PQfinish(conn);
        exit(1);
    }
}

Model::~Model() {
    PQfinish(conn);
}

std::chrono::milliseconds Model::get_duration() const {
    return duration;
}

bool Model::validate_input(const std::string& input, const std::string& type) {
    try {
        if (type == "date") {
            if (input.length() != 10 || input[4] != '-' || input[7] != '-')
                throw std::invalid_argument("Invalid date format");
        }
    }
    catch (...) {
        std::cerr << "Validation Error: Invalid input for type " << type << std::endl;
        return false;
    }

    return true;
}

PGresult* Model::execute_query(const std::string& query) {
    PGresult* result = PQexec(conn, query.c_str());
    if (PQresultStatus(result) != PGRES_TUPLES_OK && PQresultStatus(result) != PGRES_COMMAND_OK) {
        std::cerr << "Query failed: " << PQerrorMessage(conn) << std::endl;
        PQclear(result);
        return nullptr;
    }
    return result;
}

PGresult* Model::read_table(const std::string& table_name) {
    std::string query = "SELECT * FROM public.\"" + table_name + "\"";
    PGresult* result = execute_query(query);

    if (PQresultStatus(result) != PGRES_TUPLES_OK) {
        std::cerr << "Error reading data: " << PQerrorMessage(conn) << std::endl;
        PQclear(result);
        PQfinish(conn);
        return result;
    }

    return result;
}

bool Model::insert_data(const std::string& table_name, const std::string& values) {
    auto value = split_string(values);

    auto res = read_table(table_name);
    for (int i = 0; i < PQntuples(res); i++) {
        if (value[0] == PQgetvalue(res, i, 0)) {
            std::cerr << "The index is already in use" << std::endl;
            PQclear(res);
            return false;
        }
    }

    if (table_name == "ProjectParticipation") {
        if (!validate_input(value[3], "date")) {
            std::cerr << "Incorrect date." << std::endl;
            return false;
        }

        auto res1 = execute_query("SELECT \"project_id\" FROM \"Project\"");
        auto res2 = execute_query("SELECT \"student_id\" FROM \"Student\"");

        bool projectExists = false;
        bool studentExists = false;

        for (int i = 0; i < PQntuples(res1); i++) {
            if (value[1] == PQgetvalue(res1, i, 0)) {
                projectExists = true;
                break;
            }
        }
        if (!projectExists) {
            std::cerr << "The foreign key does not exist in the parent table for project_id" << std::endl;
            PQclear(res1);
            PQclear(res2);
            return false;
        }

        for (int i = 0; i < PQntuples(res2); i++) {
            if (value[2] == PQgetvalue(res2, i, 0)) {
                studentExists = true;
                break;
            }
        }
        if (!studentExists) {
            std::cerr << "The foreign key does not exist in the parent table for student_id" << std::endl;
            PQclear(res1);
            PQclear(res2);
            return false;
        }

        PQclear(res1);
        PQclear(res2);
    }
    else if (table_name == "Project") {
        auto res = execute_query("SELECT \"supervisor_id\" FROM \"Supervisor\"");
        bool supervisorExists = false;

        for (int i = 0; i < PQntuples(res); i++) {
            if (value[3] == PQgetvalue(res, i, 0)) {
                supervisorExists = true;
                break;
            }
        }
        PQclear(res);

        if (!supervisorExists) {
            std::cerr << "The foreign key does not exist in the parent table for supervisor_id" << std::endl;
            return false;
        }
    }

    std::string vals = "'";
    for (auto& val : value)
        vals += val + "', '";
    vals.erase(vals.length() - 3);

    std::string query = "INSERT INTO \"" + table_name + "\" VALUES(" + vals + ")";

    if (execute_query(query) == nullptr)
        return false;
    return true;
}

bool Model::update_data(const std::string& table_name, const std::string& values, int id) {
    auto value = split_string(values);

    if (table_name == "ProjectParticipation") {
        if (!validate_input(value[3], "date")) {
            std::cerr << "Incorrect date." << std::endl;
            return false;
        }

        auto res1 = execute_query("SELECT \"project_id\" FROM \"Project\"");
        auto res2 = execute_query("SELECT \"student_id\" FROM \"Student\"");

        bool projectExists = false;
        bool studentExists = false;

        for (int i = 0; i < PQntuples(res1); i++) {
            if (value[1] == PQgetvalue(res1, i, 0)) {
                projectExists = true;
                break;
            }
        }
        if (!projectExists) {
            std::cerr << "The foreign key does not exist in the parent table for project_id" << std::endl;
            PQclear(res1);
            PQclear(res2);
            return false;
        }

        for (int i = 0; i < PQntuples(res2); i++) {
            if (value[2] == PQgetvalue(res2, i, 0)) {
                studentExists = true;
                break;
            }
        }
        if (!studentExists) {
            std::cerr << "The foreign key does not exist in the parent table for student_id" << std::endl;
            PQclear(res1);
            PQclear(res2);
            return false;
        }

        PQclear(res1);
        PQclear(res2);
    }
    else if (table_name == "Project") {
        auto res = execute_query("SELECT \"supervisor_id\" FROM \"Supervisor\"");
        bool supervisorExists = false;

        for (int i = 0; i < PQntuples(res); i++) {
            if (value[3] == PQgetvalue(res, i, 0)) {
                supervisorExists = true;
                break;
            }
        }
        PQclear(res);

        if (!supervisorExists) {
            std::cerr << "The foreign key does not exist in the parent table for supervisor_id" << std::endl;
            return false;
        }
    }

    bool f = true;
    auto res = read_table(table_name);
    std::ostringstream oss;
    for (int i = 1; i < PQnfields(res); i++) {
        oss << "\"" << PQfname(res, i) << "\"='" << value[i - 1] << "'";
        if (i < PQnfields(res) - 1)
            oss << ", ";
    }
    std::string query = "UPDATE \"" + table_name + "\" SET " + oss.str() + " WHERE " + PQfname(res, 0) + "=" + std::to_string(id);
    PQclear(res);

    if (execute_query(query) == nullptr)
        return false;
    return true;
}

bool Model::delete_data(const std::string& table_name, int id) {
    std::string query;
    if (table_name == "Student") {
        query = "SELECT \"student_id\" FROM \"ProjectParticipation\"";
    }
    else if (table_name == "Project") {
        query = "SELECT \"project_id\" FROM \"ProjectParticipation\"";
    }
    else if (table_name == "Supervisor") {
        query = "SELECT \"project_id\" FROM \"Project\"";
    }

    bool flag = true;
    auto res = execute_query(query);
    for (int i = 0; i < PQntuples(res); i++) {
        if (PQgetvalue(res, i, 0) == std::to_string(id))
            flag = false;
    }

    if (!flag) {
        std::cerr << "The table is linked to a child table." << std::endl;
        return flag;
    }

    query = "DELETE FROM \"" + table_name + "\" WHERE \"" + PQfname(res, 0) + "\"='" + std::to_string(id) + "'";
    PQclear(res);

    if (execute_query(query) == nullptr)
        return false;
    return flag;
}

bool Model::generate_data(const std::string& table_name, int amount) {
    std::string query = "INSERT INTO \"" + table_name + "\"";
    if (table_name == "Student") {
        query = query + " (student_id, full_name, \"group\")\n" +
            "SELECT\n" +
            "ROW_NUMBER() OVER () AS student_id, \n" +
            "full_name, \n" +
            "\"group\"\n" +
            "FROM generate_series(1, 100000) AS student_id\n" +
            "CROSS JOIN (SELECT unnest(array['Ivanenko Oleksandr Petrovych', 'Shevchenko Mariya Mykolayivna', 'Kravchuk Volodymyr Ivanovych', 'Tymoshenko Andriy Pavlovych', 'Bondarenko Kateryna Oleksandrivna', 'Holub Maksym Vasylovych', 'Kuzmenko Alina Serhiivna', 'Yaremchuk Dmytro Hryhorovych', 'Melnyk Olha Anatoliyivna', 'Kovalenko Roman Mykhailovych']) AS full_name)\n" +
            "CROSS JOIN (SELECT unnest(array['AB-12', 'CD-34', 'EF-56', 'GH-78', 'IJ-90', 'KL-23', 'MN-45', 'OP-67', 'QR-89', 'ST-01']) AS \"group\")\n";
    }
    else if (table_name == "Project") {
        query = query + " (project_id, name, description, supervisor_id)\n" +
            "SELECT\n" +
            "ROW_NUMBER() OVER () AS project_id, \n" +
            "name, \n" +
            "description, \n" +
            "supervisor_id\n" +
            "FROM generate_series(1, 100000) AS project_id\n" +
            "CROSS JOIN (SELECT unnest(array['Project-A1', 'Project-B2', 'Project-C3', 'Project-D4', 'Project-E5', 'Project-F6', 'Project-G7', 'Project-H8', 'Project-I9', 'Project-J10']) AS name)\n" +
            "CROSS JOIN (SELECT unnest(array['CS: algorithms and software', 'ME: machinery design', 'EE: circuits and electronics', 'CE: construction and infrastructure', 'BA: management and finance', 'ES: ecology and sustainability', 'IT: systems and networks', 'ChE: processes and materials', 'Math: numbers and applications', 'SS: human behavior and societies']) AS description)\n" +
            "CROSS JOIN (SELECT supervisor_id FROM \"Supervisor\" AS supervisor_id)\n";
    }
    else if (table_name == "Supervisor") {
        query = query + " (supervisor_id, full_name, chair)\n" +
            "SELECT\n" +
            "ROW_NUMBER() OVER () AS supervisor_id, \n" +
            "full_name, \n" +
            "chair\n" +
            "FROM generate_series(1, 100000) AS supervisor_id\n" +
            "CROSS JOIN (SELECT unnest(array['Zinchenko Viktoriya Oleksandrivna', 'Hrytsenko Serhiy Volodymyrovych', 'Lysenko Yuliya Ivanivna', 'Pavlenko Andriy Mykolayovych', 'Tkachenko Oksana Serhiivna', 'Khomenko Petro Dmytrovych', 'Savchenko Natalia Pavlivna', 'Kovalchuk Bohdan Andriyovych', 'Dorosh Mykhailo Hryhorovych', 'Lytvyn Kateryna Mykhailivna']) AS full_name)\n" +
            "CROSS JOIN (SELECT unnest(array['CS', 'EE', 'ME', 'CSE', 'IT', 'AE', 'BME', 'CE', 'SE', 'NE']) AS chair)\n";
    }
    else if (table_name == "ProjectParticipation") {
        query = query + " (participation_id, project_id, student_id, start_date, student_role)\n" +
            "SELECT\n" +
            "ROW_NUMBER() OVER () AS participation_id, \n" +
            "project_id, \n" +
            "student_id, \n" +
            "start_date, \n" +
            "student_role\n" +
            "FROM generate_series(1, 100000) AS participation_id\n" +
            "CROSS JOIN (SELECT project_id FROM \"Project\" AS project_id)\n" +
            "CROSS JOIN (SELECT student_id FROM \"Student\" AS student_id)\n" +
            "CROSS JOIN (SELECT ('2020-02-20'::timestamp + RANDOM() * ('2023-01-10'::timestamp - '2020-02-20'::timestamp))::date AS start_date)\n" +
            "CROSS JOIN (SELECT unnest(array['Developer', 'Designer', 'Manager']) AS student_role)\n";
    }
    query = query + "ORDER BY RANDOM()\n" +
        "LIMIT " + std::to_string(amount);

    if (execute_query(query) == nullptr)
        return false;
    return true;
}

PGresult* Model::search_data(std::string input, int num) {
    std::string query;
    if (num == 1) {
        query =
            "SELECT p.name AS project_name, p.description AS project_description, s.full_name AS supervisor_name, COUNT(pp.student_id) AS student_count "
            "FROM \"Project\" p "
            "JOIN \"Supervisor\" s ON p.supervisor_id = s.supervisor_id "
            "LEFT JOIN \"ProjectParticipation\" pp ON p.project_id = pp.project_id "
            "WHERE s.full_name LIKE $1 "
            "GROUP BY p.project_id, p.name, p.description, s.full_name";
        input = "%" + input + "%";
    }
    else if (num == 2) {
        query =
            "SELECT s.full_name AS student_name, p.name AS project_name, pp.start_date "
            "FROM \"ProjectParticipation\" pp "
            "JOIN \"Student\" s ON pp.student_id = s.student_id "
            "JOIN \"Project\" p ON pp.project_id = p.project_id "
            "WHERE pp.start_date >= $1 "
            "ORDER BY pp.start_date";
    }
    else if (num == 3) {
        query =
            "SELECT s.full_name AS student_name, p.name AS project_name, pp.participation_id "
            "FROM \"ProjectParticipation\" pp "
            "JOIN \"Student\" s ON pp.student_id = s.student_id "
            "JOIN \"Project\" p ON pp.project_id = p.project_id "
            "WHERE pp.participation_id = $1 "
            "ORDER BY pp.participation_id, p.name";
    }
    else {
        std::cout << "Incorrect selection." << std::endl;
        return nullptr;
    }

    const char* paramValues[1] = { input.c_str() };

    auto start = std::chrono::high_resolution_clock::now();
    PGresult* res = PQexecParams(conn, query.c_str(), 1, nullptr, paramValues, nullptr, nullptr, 0);
    auto end = std::chrono::high_resolution_clock::now();
    duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        std::cerr << "Error executing query: " << PQerrorMessage(conn) << std::endl;
        PQclear(res);
        return nullptr;
    }

    return res;
}


std::vector<std::string> Model::split_string(const std::string& input) {
    std::vector<std::string> words;
    std::string word;
    std::stringstream ss(input);

    while (std::getline(ss, word, ',')) {
        word.erase(0, word.find_first_not_of(" \t"));
        word.erase(word.find_last_not_of(" \t") + 1);
        words.push_back(word);
    }

    return words;
}
