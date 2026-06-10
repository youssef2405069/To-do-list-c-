#include "AVL.h"
#include "FileStorage.h"
#include "Vector.h"
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

namespace {

string yesNo(bool value) {
    return value ? "Yes" : "No";
}

void printDivider(const string& label) {
    cout << "\n==== " << label << " ====\n";
}

void printTasks(const Vector<Task>& tasks, const string& header) {
    printDivider(header);
    if (tasks.empty()) {
        cout << "No tasks available." << endl;
        return;
    }

    cout << left << setw(4) << "ID" << setw(22) << "Description"
         << setw(12) << "Due Date" << setw(10) << "Priority"
         << setw(10) << "Done" << endl;

    for (const Task& task : tasks) {
        string desc = task.description.length() > 20
            ? task.description.substr(0, 20) + "..."
            : task.description;

        cout << left << setw(4) << task.id
             << setw(22) << desc
             << setw(12) << task.dueDate
             << setw(10) << task.priority
             << setw(10) << yesNo(task.completed) << endl;
    }
}

Vector<Task> buildSampleTasks() {
    Vector<Task> tasks;
    tasks.reserve(6);
    tasks.push_back(Task(1, "Buy groceries", "2025-01-10", 3));
    tasks.push_back(Task(2, "Finish report", "2025-01-08", 1));
    tasks.push_back(Task(3, "Dentist visit", "2025-01-12", 2));
    tasks.push_back(Task(4, "Call family", "2025-01-07", 4));
    tasks.push_back(Task(5, "Workout session", "2025-01-09", 5));
    tasks.push_back(Task(6, "Plan vacation", "2025-01-15", 2));
    return tasks;
}

void demonstrateVectorFeatures(const Vector<Task>& baseline) {
    printDivider("Vector class demo");

    Vector<Task> working;
    working.reserve(baseline.size());
    for (const Task& task : baseline) {
        working.push_back(task);
    }
    cout << "Working vector size after push_back: " << working.size() << endl;

    Vector<Task> copy(working); // Copy constructor
    Vector<Task> assigned;
    assigned = copy; // Copy assignment

    if (!assigned.empty()) {
        assigned[0].description += " (edited)";
        const Vector<Task>& constView = assigned;
        cout << "Const operator[] access: " << constView[0].description << endl;
    }

    if (!assigned.empty()) {
        assigned.pop_back();
        cout << "Size after pop_back: " << assigned.size() << endl;
    }

    cout << "Iterating with begin()/end():" << endl;
    for (const Task& task : assigned) {
        cout << "- " << task.id << ": " << task.description << endl;
    }

    assigned.clear();
    cout << "Vector empty after clear(): " << (assigned.empty() ? "true" : "false") << endl;
}

void bulkInsert(AVLTree& tree, const Vector<Task>& tasks) {
    for (const Task& task : tasks) {
        tree.insert(task);
    }
}

void exerciseTree(AVLTree& tree) {
    printTasks(tree.getAllTasks(), "Initial AVL contents (date/priority order)");

    if (Task* found = tree.search(2)) {
        cout << "\nSearch hit for ID 2: " << found->description << endl;
        tree.markCompleted(found->id);
    }

    if (!tree.search(999)) {
        cout << "Search miss for ID 999 (as expected)." << endl;
    }

    tree.remove(4);
    cout << "Removed task ID 4." << endl;

    printTasks(tree.getAllTasks(), "After removal and completion");

    tree.sortByIdAsc();
    printTasks(tree.getAllTasks(), "After sortByIdAsc()");

    tree.restoreOriginalSort();
    printTasks(tree.getAllTasks(), "After restoreOriginalSort()");

    tree.insert(Task(7, "Refill meds", "2025-01-11", 3));
    cout << "Inserted task ID 7 after restoring order." << endl;
    printTasks(tree.getAllTasks(), "Tree with new task inserted");
}

void demonstratePersistence(AVLTree& tree, FileStorage& storage) {
    printDivider("FileStorage demo");
    cout << "Data directory: " << storage.getDataDirectory() << endl;
    cout << "Default TXT path: " << storage.getTxtFilePath() << endl;

    const string mainFilename = "console_tasks.txt";
    Vector<Task> snapshot = tree.getAllTasks();
    storage.initializeDirectory();
    storage.saveToTxt(snapshot, mainFilename);

    const string fullPath = storage.getDataDirectory() + "/" + mainFilename;
    cout << "File exists? " << (storage.fileExists(fullPath) ? "Yes" : "No") << endl;

    Vector<Task> reloaded;
    int maxId = 0;
    storage.loadFromTxt(reloaded, maxId, mainFilename);
    cout << "Highest ID discovered on load: " << maxId << endl;
    printTasks(reloaded, "Reloaded tasks from disk");

    Task imported(maxId + 1, "Loaded+1 task", "2025-01-20", 1);
    tree.insert(imported);

    const string disposableName = "temp_console_tasks.txt";
    storage.saveToTxt(snapshot, disposableName);
    const string disposablePath = storage.getDataDirectory() + "/" + disposableName;
    cout << "Disposable file saved. Exists? " << (storage.fileExists(disposablePath) ? "Yes" : "No") << endl;
    storage.deleteFile(disposablePath);
    cout << "Disposable file exists after delete? " << (storage.fileExists(disposablePath) ? "Yes" : "No") << endl;
}

} // namespace

int main() {
    cout << "=== AVL To-Do List Console Demonstration ===" << endl;

    FileStorage storage("./tasks_data");
    AVLTree tree;

    Vector<Task> baseline = buildSampleTasks();
    demonstrateVectorFeatures(baseline);
    bulkInsert(tree, baseline);
    exerciseTree(tree);
    demonstratePersistence(tree, storage);

    printTasks(tree.getAllTasks(), "Final in-memory tree state");

    cout << "\nAll non-GUI classes exercised successfully." << endl;
    return 0;
}
