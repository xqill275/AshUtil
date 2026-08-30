#include <iostream>
#include <sstream>  
#include <AshUtil/Ashutil.h>

struct Task {
    std::string name;
    bool isDone;
};

void ViewTodo() {
    std::cout << "View TODO!\n";
}
void AddTask(const std::string &taskName, AU::FileParse &FP) {
    std::ostringstream ss;
    Task newTask;
    newTask.name = taskName;
    newTask.isDone = false;
    ss << newTask.name << " - " << newTask.isDone << "\n";
    std::string tempString = ss.str();
    FP.Write(tempString);
    AU::logMessage("ADDED NEW TASK TO TODO LIST", AU::MessageType::Succsess);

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
    AU::FileParse FP("./projects/Todo/Data/save.file");
    if (AddFlag.empty() && DoneFlag.empty()) {
        ViewTodo();
    } else if (!AddFlag.empty() && DoneFlag.empty()) {
        AddTask(AddFlag,FP);
    } else if (AddFlag.empty() && !DoneFlag.empty()) {
        DoneTask();
    }

    std::cout << "Hello World\n";
    return 0;
}