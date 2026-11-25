// todo app with add, remove, and list functions
#include <iostream>
#include <string>
#include <vector>

class TodoApp {
public:
  void addTask(const std::string &task) {
    tasks.push_back({nextTaskId++, task});
    std::cout << "Task added: " << task << std::endl;
  }

  void removeTask(const std::string &task) {
    for (auto it = tasks.begin(); it != tasks.end(); ++it) {
      if (it->description == task) {
        tasks.erase(it);
        std::cout << "Task removed: " << task << std::endl;
        return;
      }
    }
    std::cout << "Task not found: " << task << std::endl;
  }

  void listTasks() {
    if (tasks.empty()) {
      std::cout << "No tasks to display." << std::endl;
    } else {
      std::cout << "Tasks:" << std::endl;
      for (const auto &task : tasks) {
        std::cout << "- [" << task.id << "] " << task.description << std::endl;
      }
    }
  }

private:
  struct Task {
    std::size_t id;
    std::string description;
  };

  std::vector<Task> tasks;
  std::size_t nextTaskId = 1;
};

int main() {
  TodoApp app;
  std::string command;
  std::string task;

  while (true) {
    std::cout << "Enter command (add, remove, list, exit): ";
    std::cin >> command;

    if (command == "add") {
      std::cout << "Enter task to add: ";
      std::cin
          .ignore(); // Ignore the newline character left in the input buffer
      std::getline(std::cin, task);
      app.addTask(task);
    } else if (command == "remove") {
      std::cout << "Enter task to remove: ";
      std::cin
          .ignore(); // Ignore the newline character left in the input buffer
      std::getline(std::cin, task);
      app.removeTask(task);
    } else if (command == "list") {
      app.listTasks();
    } else if (command == "exit") {
      break;
    } else {
      std::cout << "Invalid command. Please try again." << std::endl;
    }
  }

  return 0;
}
