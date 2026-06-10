#include "FileStorage.h"
#include <iostream>
#include <sstream>
#include <filesystem>
#include <algorithm>

using namespace std;

FileStorage::FileStorage(const string& directory) 
    : dataDir(directory) {
    txtFilePath = dataDir + "/tasks.txt";
    initializeDirectory();
}

FileStorage::~FileStorage() {

}

// Initialize directory if it doesn't exist
bool FileStorage::initializeDirectory() {
    try {
        if (!filesystem::exists(dataDir)) {
            filesystem::create_directories(dataDir);
            return true;
        }
        return true;
    } catch (const exception& e) {
        cerr << "Error creating directory: " << e.what() << endl;
        return false;
    }
}

// Check if file exists
bool FileStorage::fileExists(const string& filePath) {
    return filesystem::exists(filePath);
}

// Delete file
bool FileStorage::deleteFile(const string& filePath) {
    try {
        if (fileExists(filePath)) {
            filesystem::remove(filePath);
            return true;
        }
        return false;
    } catch (const exception& e) {
        cerr << "Error deleting file: " << e.what() << endl;
        return false;
    }
}

// Save to TXT file 
bool FileStorage::saveToTxt(const Vector<Task>& tasks, const string& filename) {
    string filePath = dataDir + "/" + filename;
    ofstream file(filePath);
    
    if (!file.is_open()) {
        cerr << "Error opening TXT file for writing: " << filePath << endl;
        return false;
    }
    
    // Write header
    file << "ID|Description|DueDate|Priority|Completed\n";
    file << "========================================\n";
    
    // Write tasks
    for (size_t i = 0; i < tasks.size(); i++) {
        const Task& task = tasks[i];
        file << task.id << "|"
             << task.description << "|"
             << task.dueDate << "|"
             << task.priority << "|"
             << (task.completed ? "Yes" : "No") << "\n";
    }
    
    file.close();
    cout << "Tasks saved to TXT file: " << filePath << endl;
    return true;
}



// Load from TXT file
bool FileStorage::loadFromTxt(Vector<Task>& tasks, int& maxId, const string& filename) {
    string filePath = dataDir + "/" + filename;
    ifstream file(filePath);
    
    if (!file.is_open()) {
        cerr << "Error opening TXT file for reading: " << filePath << endl;
        return false;
    }
    
    tasks.clear();
    maxId = 0;
    string line;
    
    // Skip header lines
    getline(file, line); // Header
    getline(file, line); // Separator
    
    // Read tasks
    while (getline(file, line)) {
        if (line.empty()) continue;
        

        istringstream iss(line);
        string idStr, desc, date, prioStr, completedStr;
        
        getline(iss, idStr, '|');
        getline(iss, desc, '|');
        getline(iss, date, '|');
        getline(iss, prioStr, '|');
        getline(iss, completedStr, '|');
        
        try {
            int id = stoi(idStr);
            int priority = stoi(prioStr);
            bool completed = (completedStr == "Yes");
            
            // Track maximum ID
            if (id > maxId) {
                maxId = id;
            }
            
            Task task(id, desc, date, priority);
            task.completed = completed;
            tasks.push_back(task);
        } catch (const exception& e) {
            cerr << "Error parsing task from TXT: " << e.what() << endl;
            continue;
        }
    }
    
    file.close();
    cout << "Loaded " << tasks.size() << " tasks from TXT file: " << filePath << endl;
    return true;
}


