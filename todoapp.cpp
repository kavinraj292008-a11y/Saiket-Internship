#include <iostream>
#include <vector>
#include <string>
#include <limits>
struct Task {
    std::string description;
    bool isDone;

    Task(std::string desc) : description(desc), isDone(false) {}
};
void displayMenu();
void addTask(std::vector<Task>& todoList);
void viewTasks(const std::vector<Task>& todoList);
void markTaskDone(std::vector<Task>& todoList);
void removeTask(std::vector<Task>& todoList);

int main() {
    std::vector<Task> todoList;
    int choice;

    std::cout << "=== Welcome to Your To-Do List Application ===\n";

    do {
        displayMenu();
        std::cout << "Enter your choice (1-5): ";
        while (!(std::cin >> choice)) {
            std::cout << "Invalid input. Please enter a number between 1 and 5: ";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        std::cin.ignore(); 
        std::cout << "\n";
        switch (choice) {
            case 1:
                addTask(todoList);
                break;
            case 2:
                viewTasks(todoList);
                break;
            case 3:
                markTaskDone(todoList);
                break;
            case 4:
                removeTask(todoList);
                break;
            case 5:
                std::cout << "Exiting program. Goodbye!\n";
                break;
            default:
                std::cout << "Invalid option! Please try choosing again.\n";
        }
        std::cout << "\n-----------------------------------------\n";

    } while (choice != 5);

    return 0;
}
void displayMenu() {
    std::cout << "\n1. Add Task\n";
    std::cout << "2. View All Tasks\n";
    std::cout << "3. Mark Task as Done\n";
    std::cout << "4. Remove Task\n";
    std::cout << "5. Exit\n";
}
void addTask(std::vector<Task>& todoList) {
    std::string description;
    std::cout << "Enter the task description: ";
    std::getline(std::cin, description);

    if (description.empty()) {
        std::cout << "Task description cannot be empty!\n";
        return;
    }

    todoList.push_back(Task(description));
    std::cout << "Task added successfully!\n";
}
void viewTasks(const std::vector<Task>& todoList) {
    if (todoList.empty()) {
        std::cout << "Your to-do list is currently empty.\n";
        return;
    }

    std::cout << "--- Your Current Tasks ---\n";
    for (size_t i = 0; i < todoList.size(); ++i) {
        std::string status = todoList[i].isDone ? "[X] Done" : "[ ] Pending";
        std::cout << i + 1 << ". " << status << " - " << todoList[i].description << "\n";
    }
}
void markTaskDone(std::vector<Task>& todoList) {
    if (todoList.empty()) {
        std::cout << "No tasks available to mark as done.\n";
        return;
    }

    viewTasks(todoList);
    size_t taskNumber;
    std::cout << "\nEnter the task number to mark as done: ";
    std::cin >> taskNumber;

    if (taskNumber > 0 && taskNumber <= todoList.size()) {
        todoList[taskNumber - 1].isDone = true;
        std::cout << "Task \"" << todoList[taskNumber - 1].description << "\" is now marked as complete!\n";
    } else {
        std::cout << "Invalid task number selection.\n";
    }
}
void removeTask(std::vector<Task>& todoList) {
    if (todoList.empty()) {
        std::cout << "No tasks available to remove.\n";
        return;
    }

    viewTasks(todoList);
    size_t taskNumber;
    std::cout << "\nEnter the task number to remove: ";
    std::cin >> taskNumber;

    if (taskNumber > 0 && taskNumber <= todoList.size()) {
        std::string removedDesc = todoList[taskNumber - 1].description;
        todoList.erase(todoList.begin() + (taskNumber - 1));
        std::cout << "Successfully removed task: \"" << removedDesc << "\"\n";
    } else {
        std::cout << "Invalid task number selection.\n";
    }
}