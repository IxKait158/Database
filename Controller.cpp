#include "Controller.h"

void Controller::run() {
	while (true) {
		view.show_menu();
		int choice = view.get_user_choise();

		switch (choice) {
		case 1:
			read_table();
			break;
		case 2:
			add_data();
			break;
		case 3:
			update_data();
			break;
		case 4:
			delete_data();
			break;
		case 5:
			generate_data();
			break;
		case 6:
			find_data();
			break;
		case 7:
			return;
		default:
			std::cout << "Incorrect selection, try again." << std::endl;
		}
	}
}

void Controller::print_result(PGresult* res) {
	int ncols = PQnfields(res);
	int nrows = PQntuples(res);
	std::vector<int> col_widths(ncols, 0);

	for (int j = 0; j < ncols; j++) {
		col_widths[j] = std::max(col_widths[j], static_cast<int>(strlen(PQfname(res, j))));

		for (int i = 0; i < nrows; i++)
			col_widths[j] = std::max(col_widths[j], static_cast<int>(strlen(PQgetvalue(res, i, j))));
	}

	std::cout << std::endl;
	for (int i = 0; i < ncols; i++)
		std::cout << std::left << std::setw(col_widths[i]) << PQfname(res, i) << " | ";
	std::cout << std::endl;

	for (int i = 0; i < ncols; i++)
		std::cout << std::string(col_widths[i], '-') << "-+-";
	std::cout << std::endl;

	for (int i = 0; i < nrows; i++) {
		for (int j = 0; j < ncols; j++)
			std::cout << std::left << std::setw(col_widths[j]) << PQgetvalue(res, i, j) << " | ";
		std::cout << std::endl;
	}
}

void Controller::read_table() {
	std::string table = view.get_table_name();

	try {
		auto res = model.read_table(table);
		if (res != nullptr) {
			print_result(res);
			std::cout << std::endl;
		}
		else
			std::cout << "Cant read data\n" << std::endl;
	}
	catch (const std::exception& e) {
		std::cerr << e.what() << std::endl;
	}
}


void Controller::add_data() {
	std::string table = view.get_table_name();
	std::string values = view.get_values();

	try {
		if (model.insert_data(table, values))
			std::cout << "Data added successfully.\n" << std::endl;
		else
			std::cout << "No data added.\n" << std::endl;
	}
	catch (const std::exception& e) {
		std::cerr << e.what() << std::endl;
	}
}

void Controller::update_data() {
	std::string table = view.get_table_name();
	std::string values = view.get_values();
	int id = view.get_id();

	try {
		if (model.update_data(table, values, id))
			std::cout << "Data updated successfully.\n" << std::endl;
		else
			std::cout << "No data updated\n" << std::endl;
	}
	catch (const std::exception& e) {
		std::cerr << e.what() << std::endl;
	}
}

void Controller::delete_data() {
	std::string table = view.get_table_name();
	int id = view.get_id();

	try {
		if (model.delete_data(table, id))
			std::cout << "Data deleted successfully.\n" << std::endl;
		else
			std::cout << "No data deleted\n" << std::endl;
	}
	catch (const std::exception& e) {
		std::cerr << e.what() << std::endl;
	}
}

void Controller::generate_data() {
	std::string table = view.get_table_name();
	int num = view.get_num();

	try {
		if (model.generate_data(table, num))
			std::cout << "Data generated successfully.\n" << std::endl;
		else
			std::cout << "No data generated.\n" << std::endl;
	}
	catch (const std::exception& e) {
		std::cerr << e.what() << std::endl;
	}
}

void Controller::find_data() {
	view.find_menu();
	int choice = view.get_user_choise();
	std::string input = view.get_cond();

	try {
		auto res = model.search_data(input, choice);

		if (res != nullptr) {
			print_result(res);
			std::cout << "\nSearch speed: " << model.get_duration().count() << " ms\n" << std::endl;
		}
		else
			std::cout << "No data found.\n" << std::endl;
	}
	catch (const std::exception& e) {
		std::cerr << e.what() << std::endl;
	}
}