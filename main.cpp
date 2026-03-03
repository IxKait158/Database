#include "Controller.h"
#include <locale>

int main() {
    std::setlocale(LC_ALL, "en_US.UTF-8");

    const std::string conninfo = "dbname=postgres user=postgres password=1234 host=localhost";

    try {
        Model model(conninfo);
        View view;
        Controller controller(model, view);
        controller.run();
    }
    catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
    }

    return 0;
}