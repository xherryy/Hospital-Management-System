#include <iostream>
#include <fstream>
#include <vector> //Dynamic array functionality
#include <string>
#include <iomanip> //setw
#include <limits>

using namespace std;

//Hard-coded admin user
const string ADMIN_USERNAME = "admin";
const string ADMIN_PASSWORD = "admin123";

class Hospital {
private:
    string name;
    string address;

public:
    Hospital(string n, string a) : name(n), address(a) {}

    void displayHospital() const {
        cout << "Welcome to " << name << ", " << address << endl;
    }

    // Get Methods
    string getName() const { return name; }
    string getAddress() const { return address; }
};

class Department : public Hospital {
private:
    int id;
    string deptName;

public:
    Department(string n, string a, int i, string dn)
        : Hospital(n, a), id(i), deptName(dn) {}

    void displayDepartment() const {
        cout << id << setw(10) << deptName << endl;
    }

    // Get Methods
    int getDeptID() const { return id; }
    string getDeptName() const { return deptName; }

    // Saving department to file
    void saveToFile(string filename) {
        ofstream file;
        file.open(filename, ios::out | ios::app); // Open/create file in append mode
        if (file.is_open()) {
            file << id << setw(8) << deptName
                 << setw(15) << getName()
                 << setw(15) << getAddress() << endl;
            file.close();
            cout << "Department data saved to " << filename << " successfully." << endl;
        }
        else {
            cout << "Error: Unable to open file." << endl;
        }
    }
};

class Person {
private:
    string name;
    string gender;
    int age;

public:
    Person(string n, string g, int a) : name(n), gender(g), age(a) {}

    // Get Methods
    string getName() const { return name; }
    string getGender() const { return gender; }
    int getAge() const { return age; }

    void displayPerson() const {
        cout << "Name: " << name << endl;
        cout << "Gender: " << gender << endl;
        cout << "Age: " << age << endl;
    }
};

class Patient : public Person {
private:
    string ailment;
    string consultant;
    int Bill;

public:
    Patient(string n, string g, int a, string ail, string con, int b)
        : Person(n, g, a), ailment(ail), consultant(con), Bill(b) {} //Constructor

    // Get Methods
    string getAilment() const { return ailment; }
    string getConsultant() const { return consultant; }
    double getBill() const { return Bill; }

    void displayPatient() const {
        displayPerson();
        cout << "Ailment: " << ailment << endl;
        cout << "Consultant: " << consultant << endl;
        cout << "Total Bill: " << Bill << endl;
    }

    void saveToFile(string filename) {
        ofstream file;
        file.open(filename, ios::out | ios::app); //Open/create file in append mode
        if (file.is_open()) {
            file << getName() << setw(15) << getGender()
                 << setw(15) << getAge()
                 << setw(15) << ailment
                 << setw(15) << consultant
                 << setw(15) << Bill << endl;
            file.close();
            cout << "Patient data saved to " << filename << " successfully." << endl;
        }
        else {
            cout << "Error: Unable to open file." << endl;
        }
    }
};

class Doctor : public Person {
private:
    string specialty;

public:
    Doctor(string n, string g, int a, string sp)
        : Person(n, g, a), specialty(sp) {}

    // Get Methods
    string getSpecialty() const { return specialty; }

    void displayDoctor() const {
        displayPerson();
        cout << "Specialty: " << specialty << endl;
    }

    void saveToFile(string filename) {
        ofstream file;
        file.open(filename, ios::out | ios::app);
        if (file.is_open()) {
            file << getName() << setw(15) << getGender()
                 << setw(15) << getAge()
                 << setw(15) << specialty << endl;
            file.close();
            cout << "Doctor data saved to " << filename << " successfully." << endl;
        }
        else {
            cout << "Error: Unable to open file." << endl;
        }
    }
};

// Structure to hold user data
struct User {
    string username;
    string password;
};

// Load users from file and store them in a vector
vector<User> loadUsers(string filename) {
    vector<User> users;
    ifstream file(filename);
    if (file.is_open()) {
        User user;
        while (file >> user.username >> user.password) {
            users.push_back(user); // Add user to the vector
        }
        file.close();
    }
    return users;
}

// Save new user to file
void saveUser(string filename, string username, string password) {
    ofstream file;
    file.open(filename, ios::out | ios::app); //Open/create file in append mode
    if (file.is_open()) {
        file << username << setw(15) << password << endl;
        file.close();
    }
}

// Login function to authenticate users
bool login(const string& filename, string& loggedInUser) {
    vector<User> users = loadUsers(filename); // Load users into vector
    string username, password;

    cout << "Enter username: ";
    cin >> username;
    cout << "Enter password: ";
    cin >> password;

    // Check admin login
    if (username == ADMIN_USERNAME && password == ADMIN_PASSWORD) {
        cout << "Admin login successful!" << endl;
        loggedInUser = username;
        return true;
    }

    // Check normal users
    for (const auto& user : users) {
        if (user.username == username && user.password == password) {
            cout << "Login successful!" << endl;
            loggedInUser = username;
            return true;
        }
    }

    cout << "Login failed! Invalid username or password." << endl;
    return false;
}

// Add new user (restricted to admin user)
void addUser(string filename, string loggedInUser) {
    if (loggedInUser != ADMIN_USERNAME) {
        cout << "Only admin can add new users!" << endl;
        return;
    }

    string username, password;
    cout << "Enter username to add: ";
    cin >> username;
    cout << "Enter password for new user: ";
    cin >> password;

    saveUser(filename, username, password);
    cout << "New user added successfully!" << endl;
}

void addHospitalDepartments(string filename, string loggedInUser) {
    if (loggedInUser != ADMIN_USERNAME) {
        cout << "Only admin can add departments!" << endl;
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string name, address, deptName;
    int deptID;
    char addDeptChoice;

    cout << "Enter hospital name: ";
    getline(cin, name);
    cout << "Enter hospital address: ";
    getline(cin, address);

    do {
        cout << "Enter department ID: ";
        cin >> deptID;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter department name: ";
        getline(cin, deptName);

        Department d1(name, address, deptID, deptName);
        d1.saveToFile(filename);

        cout << "Do you want to add another department? (y/n): ";
        cin >> addDeptChoice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    } while (addDeptChoice == 'y' || addDeptChoice == 'Y');
}

void addDoctor(string filename, string loggedInUser) {
    if (loggedInUser != ADMIN_USERNAME) {
        cout << "Only admin can add doctors!" << endl;
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string name, gender, specialty;
    int age;

    cout << "Enter Doctor's name: ";
    getline(cin, name);
    cout << "Enter Doctor's gender: ";
    getline(cin, gender);
    cout << "Enter Doctor's age: ";
    cin >> age;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter Doctor's specialty: ";
    getline(cin, specialty);

    Doctor dr(name, gender, age, specialty);
    dr.saveToFile(filename);
}

// Register a new patient
void registerPatient(string filename) {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string name, gender, ailment, consultant;
    int age, bill;

    cout << "Enter patient's name: ";
    getline(cin, name);
    cout << "Enter patient's gender: ";
    getline(cin, gender);
    cout << "Enter patient's age: ";
    cin >> age;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter patient's ailment: ";
    getline(cin, ailment);
    cout << "Enter patient's consultant: ";
    getline(cin, consultant);
    cout << "Enter bill amount: ";
    cin >> bill;

    Patient p(name, gender, age, ailment, consultant, bill);
    p.displayPatient();
    p.saveToFile(filename);
}

// Display menu options and get user input
int showOptions() {
    cout << "Enter 1 to add hospital departments " << endl;
    cout << "Enter 2 to add a new user" << endl;
    cout << "Enter 3 to login" << endl;
    cout << "Enter 4 to add a new doctor" << endl;
    cout << "Enter 5 to register a patient & display bill" << endl;
    cout << "Enter 6 to exit" << endl;

    int x;
    cin >> x;
    return x;
}

// Main menu to handle different functionalities
void menu() {
    const string userFile = "users.txt";
    const string deptFile = "hospitalData.txt";
    const string doctorFile = "Doctors.txt";
    const string patientFile = "patients.txt";

    bool loggedIn = false;
    string loggedInUser;

    while (true) {
        int choice = showOptions();

        if (!loggedIn && choice != 3 && choice != 6) {
            cout << "You need to login first!" << endl;
            continue;
        }

        switch (choice) {
        case 1:
            addHospitalDepartments(deptFile, loggedInUser);
            break;
        case 2:
            addUser(userFile, loggedInUser);
            break;
        case 3:
            loggedIn = login(userFile, loggedInUser);
            break;
        case 4:
            addDoctor(doctorFile, loggedInUser);
            break;
        case 5:
            registerPatient(patientFile);
            break;
        case 6:
            cout << "Exiting program..." << endl;
            exit(0);
        default:
            cout << "Invalid option! Please try again." << endl;
        }

        cout << endl << endl << "PRESS ENTER TO CONTINUE";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cin.get();
        system("CLS"); // Problem 6 intentionally NOT fixed
    }
}

int main() {
    menu();
    return 0;
}
