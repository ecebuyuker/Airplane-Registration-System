#include <iostream>
#include <fstream>
#include <string>

using namespace std;

// Airplane class definition
class Airplane {
private:
    int planeID;
    string model;
    int capacity;
    string company;
    int year;
    string country;
    string status;

public:
    // Constructor
    Airplane() : planeID(0), capacity(0), year(0) {}
    
    Airplane(int id, string mdl, int cap, string comp, int yr, string ctry, string stat) 
        : planeID(id), model(mdl), capacity(cap), company(comp), year(yr), country(ctry), status(stat) {}

    // Getters
    int getPlaneID() const { return planeID; }
    string getModel() const { return model; }
    int getCapacity() const { return capacity; }
    string getCompany() const { return company; }
    int getYear() const { return year; }
    string getCountry() const { return country; }
    string getStatus() const { return status; }

    // Setters
    void setPlaneID(int id) { planeID = id; }
    void setModel(string mdl) { model = mdl; }
    void setCapacity(int cap) { capacity = cap; }
    void setCompany(string comp) { company = comp; }
    void setYear(int yr) { year = yr; }
    void setCountry(string ctry) { country = ctry; }
    void setStatus(string stat) { status = stat; }

    // Display method
    void display() const {
        cout << planeID << "\t" 
             << model << "\t" 
             << capacity << "\t" 
             << company << "\t" 
             << year << "\t" 
             << country << "\t" 
             << status << "\n";
    }

    // Writing a file method
    void writeToFile(ofstream& out) const {
        out << planeID << "\n"
            << model << "\n"
            << capacity << "\n"
            << company << "\n"
            << year << "\n"
            << country << "\n"
            << status << "\n";
    }

    // Reading a file method
    void readFromFile(ifstream& in) {
        in >> planeID;
        in.ignore();
        getline(in, model);
        in >> capacity;
        in.ignore();
        getline(in, company);
        in >> year;
        in.ignore();
        getline(in, country);
        getline(in, status);
    }
};

// Global variables
Airplane* airplanes = nullptr;
int planeCount = 0;
int arrayCapacity = 2; // We start with small capacity
const string DATA_FILE = "airplanes.txt";

// Functions
void printMainMenu();
void insertNewRow();
void displayTable();
void findMenu();
void expandArray();
void saveToFile();
void loadFromFile();
bool isUniqueID(int id, int excludeIndex = -1);
void findAllMatches(int criteriaType, int*& results, int& resultCount);
void editSingleRow(int index);
void deleteRow(int index);

// To expand dynamic array
void expandArray() {
    int newCapacity = arrayCapacity * 2;
    Airplane* newArray = new Airplane[newCapacity];
    
    for (int i = 0; i < planeCount; i++) {
        newArray[i] = airplanes[i];
    }
    
    delete[] airplanes;
    airplanes = newArray;
    arrayCapacity = newCapacity;
    
    cout << "Array expanded to capacity: " << arrayCapacity << "\n";
}

// We check the uniqueness of ID
bool isUniqueID(int id, int excludeIndex) {
    for (int i = 0; i < planeCount; i++) {
        if (i != excludeIndex && airplanes[i].getPlaneID() == id) {
            return false;
        }
    }
    return true;
}

// Save data to file
void saveToFile() {
    ofstream outFile(DATA_FILE);
    
    if (!outFile) {
        cout << "Error: Could not open file for writing!\n";
        return;
    }
    
    outFile << planeCount << "\n";
    
    for (int i = 0; i < planeCount; i++) {
        airplanes[i].writeToFile(outFile);
    }
    
    outFile.close();
    cout << "Data saved to file successfully.\n";
}

// Load data from file
void loadFromFile() {
    ifstream inFile(DATA_FILE);
    
    if (!inFile) {
        cout << "No existing data file found. Starting fresh.\n";
        return;
    }
    
    int fileCount;
    inFile >> fileCount;
    inFile.ignore();
    
    for (int i = 0; i < fileCount; i++) {
        if (planeCount >= arrayCapacity) {
            expandArray();
        }
        
        airplanes[planeCount].readFromFile(inFile);
        planeCount++;
    }
    
    inFile.close();
    cout << "Loaded " << planeCount << " records from file.\n";
}

// Main menu
void printMainMenu() {
    cout << "\n----- AIRPLANE TABLE -----\n";
    cout << "1. New\n";
    cout << "2. Find\n";
    cout << "3. List\n";
    cout << "4. Exit\n";
    cout << "Choose: ";
}

// Add new airplane
void insertNewRow() {
    if (planeCount >= arrayCapacity) {
        expandArray();
    }

    cout << "\n----- Add New Airplane -----\n";

    int tempID;
    bool isUnique = false;

    while (!isUnique) {
        cout << "PlaneID (int): ";
        cin >> tempID;

        if (isUniqueID(tempID)) {
            isUnique = true;
        } else {
            cout << "Error: PlaneID " << tempID << " already exists! Please enter a unique ID.\n";
        }
    }
    
    cin.ignore();

    string model, company, country, status;
    int capacity, year;

    cout << "Model (Boeing 737 etc.): ";
    getline(cin, model);

    cout << "Capacity (int): ";
    cin >> capacity;
    cin.ignore();

    cout << "Company (THY etc.): ";
    getline(cin, company);

    cout << "Year (int): ";
    cin >> year;
    cin.ignore();

    cout << "Country: ";
    getline(cin, country);

    cout << "Status (in-service etc.): ";
    getline(cin, status);

    airplanes[planeCount] = Airplane(tempID, model, capacity, company, year, country, status);
    planeCount++;
    
    cout << "A new plane was added. Total planes: " << planeCount << "/" << arrayCapacity << "\n";
}

// Displaying table
void displayTable() {
    if (planeCount == 0) {
        cout << "Table is empty.\n";
        return;
    }

    cout << "\n------ AIRPLANE TABLE ------\n";
    cout << "ID\tModel\t\tCap.\tComp.\tYear\tCountry\tStatus\n";
    cout << "--------------------------------------------------------------------\n";

    for (int i = 0; i < planeCount; i++) {
        airplanes[i].display();
    }
    cout << "\nTotal Records: " << planeCount << " | Array Capacity: " << arrayCapacity << "\n";
}

// Find matches
void findAllMatches(int criteriaType, int*& results, int& resultCount) {
    resultCount = 0;
    results = new int[planeCount];

    if (criteriaType == 1) { // ID
        int key; 
        cout << "Enter PlaneID: "; 
        cin >> key;
        for (int i = 0; i < planeCount; i++) {
            if (airplanes[i].getPlaneID() == key) 
                results[resultCount++] = i;
        }
    } 
    else if (criteriaType == 2) { // Model
        cin.ignore();
        string key; 
        cout << "Enter Model: "; 
        getline(cin, key);
        for (int i = 0; i < planeCount; i++) {
            if (airplanes[i].getModel() == key) 
                results[resultCount++] = i;
        }
    } 
    else if (criteriaType == 3) { // Capacity
        int key; 
        cout << "Enter Capacity: "; 
        cin >> key;
        for (int i = 0; i < planeCount; i++) {
            if (airplanes[i].getCapacity() == key) 
                results[resultCount++] = i;
        }
    } 
    else if (criteriaType == 4) { // Company
        cin.ignore();
        string key; 
        cout << "Enter Company: "; 
        getline(cin, key);
        for (int i = 0; i < planeCount; i++) {
            if (airplanes[i].getCompany() == key) 
                results[resultCount++] = i;
        }
    }
    else if (criteriaType == 5) { // Year
        int key; 
        cout << "Enter Year: "; 
        cin >> key;
        for (int i = 0; i < planeCount; i++) {
            if (airplanes[i].getYear() == key) 
                results[resultCount++] = i;
        }
    }
    else if (criteriaType == 6) { // Country
        cin.ignore();
        string key; 
        cout << "Enter Country: "; 
        getline(cin, key);
        for (int i = 0; i < planeCount; i++) {
            if (airplanes[i].getCountry() == key) 
                results[resultCount++] = i;
        }
    }
    else if (criteriaType == 7) { // Status
        cin.ignore();
        string key; 
        cout << "Enter Status: "; 
        getline(cin, key);
        for (int i = 0; i < planeCount; i++) {
            if (airplanes[i].getStatus() == key) 
                results[resultCount++] = i;
        }
    }
}

// For editing single row
void editSingleRow(int i) {
    char answer;
    cout << "\n----- Edit Airplane Record (ID: " << airplanes[i].getPlaneID() << ") -----\n";

    // PlaneID
    cout << "Current PlaneID: " << airplanes[i].getPlaneID() << " | Change? (y/n): ";
    cin >> answer;
    if (answer == 'y' || answer == 'Y') {
        int tempID;
        bool isUnique = false;
        while (!isUnique) {
            cout << "New PlaneID: ";
            cin >> tempID;
            if (isUniqueID(tempID, i)) {
                isUnique = true;
                airplanes[i].setPlaneID(tempID);
            } else {
                cout << "Error: ID " << tempID << " is used by another record!\n";
            }
        }
    }

    // Model
    cout << "Current Model: " << airplanes[i].getModel() << " | Change? (y/n): ";
    cin >> answer;
    if (answer == 'y' || answer == 'Y') {
        cin.ignore();
        string temp;
        cout << "New Model: "; 
        getline(cin, temp);
        airplanes[i].setModel(temp);
    }

    // Capacity
    cout << "Current Capacity: " << airplanes[i].getCapacity() << " | Change? (y/n): ";
    cin >> answer;
    if (answer == 'y' || answer == 'Y') {
        int temp;
        cout << "New Capacity: "; 
        cin >> temp;
        airplanes[i].setCapacity(temp);
    }

    // Company
    cout << "Current Company: " << airplanes[i].getCompany() << " | Change? (y/n): ";
    cin >> answer;
    if (answer == 'y' || answer == 'Y') {
        cin.ignore();
        string temp;
        cout << "New Company: "; 
        getline(cin, temp);
        airplanes[i].setCompany(temp);
    }

    // Year
    cout << "Current Year: " << airplanes[i].getYear() << " | Change? (y/n): ";
    cin >> answer;
    if (answer == 'y' || answer == 'Y') {
        int temp;
        cout << "New Year: "; 
        cin >> temp;
        airplanes[i].setYear(temp);
    }

    // Country
    cout << "Current Country: " << airplanes[i].getCountry() << " | Change? (y/n): ";
    cin >> answer;
    if (answer == 'y' || answer == 'Y') {
        cin.ignore();
        string temp;
        cout << "New Country: "; 
        getline(cin, temp);
        airplanes[i].setCountry(temp);
    }

    // Status
    cout << "Current Status: " << airplanes[i].getStatus() << " | Change? (y/n): ";
    cin >> answer;
    if (answer == 'y' || answer == 'Y') {
        cin.ignore();
        string temp;
        cout << "New Status: "; 
        getline(cin, temp);
        airplanes[i].setStatus(temp);
    }

    cout << "Record updated.\n";
}

// To delete row
void deleteRow(int i) {
    for (int j = i; j < planeCount - 1; j++) {
        airplanes[j] = airplanes[j + 1];
    }
    planeCount--;
}

// Find menu
void findMenu() {
    int searchChoice;
    
    cout << "\n----- Search Criteria -----\n";
    cout << "1. PlaneID\n2. Model\n3. Capacity\n4. Company\n5. Year\n6. Country\n7. Status\n";
    cout << "Choose criteria (1-7): ";
    cin >> searchChoice;

    if (searchChoice < 1 || searchChoice > 7) {
        cout << "Invalid criteria.\n";
        return;
    }

    int* searchResults;
    int searchResultCount;
    
    findAllMatches(searchChoice, searchResults, searchResultCount);

    if (searchResultCount == 0) {
        cout << "No such plane was found.\n";
        delete[] searchResults;
        return;
    }

    cout << "\n----- Found " << searchResultCount << " record(s) -----\n";
    cout << "No | ID\tModel\t\tCap.\tComp.\tYear\tCountry\tStatus\n";
    cout << "--------------------------------------------------------------------\n";

    for (int k = 0; k < searchResultCount; k++) {
        int realIndex = searchResults[k];
        cout << "[" << (k + 1) << "] ";
        airplanes[realIndex].display();
    }

    int selectedNo;
    cout << "\nEnter the row number to Edit/Delete (or 0 to Cancel): ";
    cin >> selectedNo;

    if (selectedNo <= 0 || selectedNo > searchResultCount) {
        cout << "Operation cancelled.\n";
        delete[] searchResults;
        return;
    }

    int targetIndex = searchResults[selectedNo - 1];

    int actionChoice;
    cout << "\nSelected Record (ID: " << airplanes[targetIndex].getPlaneID() << ")\n";
    cout << "1. Edit\n2. Delete\n3. Cancel\nChoose: ";
    cin >> actionChoice;

    if (actionChoice == 1) {
        editSingleRow(targetIndex);
    } else if (actionChoice == 2) {
        deleteRow(targetIndex);
        cout << "The plane is deleted.\n";
    } else {
        cout << "Cancelled.\n";
    }

    delete[] searchResults;
}

// Main function
int main() {
    // First we initialize the dynamic array
    airplanes = new Airplane[arrayCapacity];
    
    // To load the existing data from file
    loadFromFile();
    
    int choice;

    while (true) {
        printMainMenu();
        cin >> choice;

        if (choice == 1) {
            insertNewRow();
        } else if (choice == 2) {
            findMenu();
        } else if (choice == 3) {
            displayTable();
        } else if (choice == 4) {
            saveToFile();
            cout << "Program is done.\n";
            break;
        } else {
            cout << "Invalid choice, try again.\n";
        }
    }

    // We clean the dynamic memory
    delete[] airplanes;

    return 0;
}