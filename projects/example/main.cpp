#include <iostream>
#include <AshUtil/Ashutil.h>

int main(int argc, char *argv[]) {
    std::cout << "Hello World\n";

    AU::ArgParse AP(argc, argv, "a:{}z");
    AP.Parse();

    auto results = AP.getResults();

    for (auto [flag, value] : results) {
        if (std::holds_alternative<bool>(value)) {
            std::cout << "-"
                      << flag
                      << ": "
                      << (std::get<bool>(value) ? "true" : "false")
                      << "\n";
        } else {
            std::cout << "-"
                      << flag
                      << ": "
                      << std::get<std::string>(value)
                      << "\n";
        }
    }
}