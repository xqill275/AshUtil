#include <iostream>
#include <AshUtil/Ashutil.h>

void ViewTodo() {
    std::cout << "View TODO!\n";
}
void AddTask() {
    std::cout << "Add TODO!\n";
}
void DoneTask() {
    std::cout << "Done TODO!\n";
}

int main(int argc, char *argv[]) {
    // WHAT DO I WANT:
    // when a user uses the argument -a <task> it will add the task to the todo list 
    // when a user uses the argument -d <task/number> it will mark that task as done
    // when a user uses the command with no argument it will just display the todo list
    // it will then save these to a file to make it persistant

    if (argc > 3) {
        std::cout << "Help: \n";
        std::cout << "-a <task> - adds a task to the todo list\n";
        std::cout << "-d <task num> - marks a task as complete\n";
        std::cout << "./Todo <no argument> - view the todo list\n";
        exit(0);
    }
    AU::ArgParse AP(argc, argv, "a:{}d:{}");
    AP.Parse();
    std::map<char, AU::AshType> results = AP.getResults();
    std::string AddFlag = std::get<std::string>(results.at('a'));
    std::string DoneFlag = std::get<std::string>(results.at('d'));
    if (AddFlag.empty() && DoneFlag.empty()) {
        ViewTodo();
    } else if (!AddFlag.empty() && DoneFlag.empty()) {
        AddTask();
    } else if (AddFlag.empty() && !DoneFlag.empty()) {
        DoneTask();
    }

    std::cout << "Hello World\n";
    return 0;
}