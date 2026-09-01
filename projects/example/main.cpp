#include <iostream>
#include <sstream>
#include <AshUtil/Ashutil.h>

int main(int argc, char *argv[]) {
    std::cout << "Hello World\n";

    AU::ArgParse AP(argc, argv, "a:{}z");
    AP.Parse();

    auto results = AP.GetResults();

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

    int age = 10;
    std::string name = "ASHLEY";
    std::stringstream test;
    test << "Hello" << " " << name << " you are " << age;
    AU::CoutWithForegroundColour(test, AU::Colours::Magenta);
    return 0;
}