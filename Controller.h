#pragma once
#include <iomanip>

#include "Model.h"
#include "View.h"

class Controller {
public:
	Controller(Model& model, View& view) : model(model), view(view) {}

	void run();

private:
	Model& model;
	View& view;

	void print_result(PGresult* res);

	void read_table();
	void add_data();
	void update_data();
	void delete_data();
	void generate_data();
	void find_data();
};