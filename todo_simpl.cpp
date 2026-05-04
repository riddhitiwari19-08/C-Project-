#include <iostream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;

const string FILE_NAME = "tasks.txt";

vector<string> loadTasks() {
    vector<string> tasks;
    ifstream file(FILE_NAME);
    string line;
    while (getline(file, line))
        tasks.push_back(line);
    file.close();
    return tasks;
}

void saveTasks(const vector<string>& tasks) {
    ofstream file(FILE_NAME);
    for (const string& t : tasks)
        file << t << "\n";
    file.close();
}

void viewTasks(const vector<string>& tasks) {
    if (tasks.empty()) {
        cout << "\n  No tasks found!\n";
        return;
    }
    cout << "\n  ---- YOUR TASKS ----\n";
    for (int i = 0; i < (int)tasks.size(); i++)
        cout << "  " << i + 1 << ". " << tasks[i] << "\n";
    cout << "  --------------------\n";
}

void addTask(vector<string>& tasks) {
    cout << "\n  Enter task: ";
    cin.ignore();
    string task;
    getline(cin, task);
    tasks.push_back(task);
    saveTasks(tasks);
    cout << "  Task added!\n";
}

void deleteTask(vector<string>& tasks) {
    viewTasks(tasks);
    if (tasks.empty()) return;
    cout << "\n  Enter task number to delete: ";
    int n;
    cin >> n;
    if (n < 1 || n > (int)tasks.size()) {
        cout << "  Invalid number!\n";
        return;
    }
    tasks.erase(tasks.begin() + n - 1);
    saveTasks(tasks);
    cout << "  Task deleted!\n";
}

int main() {
    vector<string> tasks = loadTasks();
    int choice;

    while (true) {
        cout << "\n===== TO-DO LIST =====\n";
        cout << "1. View Tasks\n";
        cout << "2. Add Task\n";
        cout << "3. Delete Task\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: viewTasks(tasks);  break;
            case 2: addTask(tasks);    break;
            case 3: deleteTask(tasks); break;
            case 0:
                cout << "Goodbye!\n";
                return 0;
            default:
                cout << "Invalid choice!\n";
        }
    }
}
