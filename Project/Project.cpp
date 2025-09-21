#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

class Task {
private:
    string title;
    bool done;

public:
    Task(string t, bool d = false) {
        title = t;
        done = d;
    }

    void display(int index) {
        cout << index + 1 << ". " << title << (done ? " [Done]" : " [Pending]") << endl;
    }

    string getTitle() { return title; }
    bool isDone() { return done; }
    void markDone() { done = true; }
};

// Save tasks to file
void saveTasks(vector<Task>& tasks) {
    ofstream file("tasks.txt");
    for (auto &task : tasks) {
        file << task.getTitle() << "," << task.isDone() << endl;
    }
    file.close();
}

// Load tasks from file
void loadTasks(vector<Task>& tasks) {
    ifstream file("tasks.txt");
    string title;
    bool done;
    while (getline(file, title, ',')) {
        file >> done;
        file.ignore(); // skip newline
        tasks.push_back(Task(title, done));
    }
    file.close();
}

int main() {
    vector<Task> tasks;
    loadTasks(tasks);

    int choice;
    do {
        cout << "\n1. Add Task\n2. View Tasks\n3. Mark Task as Done\n4. Exit\nChoice: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            string title;
            cout << "Enter task: ";
            getline(cin, title);
            tasks.push_back(Task(title));
            saveTasks(tasks);
        }
        else if (choice == 2) {
            for (int i = 0; i < tasks.size(); i++) {
                tasks[i].display(i);
            }
        }
        else if (choice == 3) {
            int num;
            cout << "Enter task number: ";
            cin >> num;
            if (num > 0 && num <= tasks.size()) {
                tasks[num - 1].markDone();
                saveTasks(tasks);
            }
        }
    } while (choice != 4);

    return 0;
}
