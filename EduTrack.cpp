#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <string>
#include <limits>
#include <algorithm>
using namespace std;

struct Studentsofschool
{
    string name;
    int studentID;
    char gender;
    float gpa;
    char section;
};

// Validated Integer Input
int getIntInput(string msg)
{
    int value;
    cout << msg;
    while (true)
    {
        if (cin >> value)
            return value;
        cout << "Invalid input! Enter a number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Validated Float Input
float getFloatInput(string msg)
{
    float value;
    cout << msg;
    while (true)
    {
        if (cin >> value)
            return value;
        cout << "Invalid input! Enter a valid number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Validated char input (letter only)
char getCharInput(string msg)
{
    char c;
    cout << msg;
    while (true)
    {
        cin >> c;
        if (isalpha(c))
            return c;
        cout << "Invalid input! Enter a letter: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Validated name input (no numbers allowed)
string getStringInput(string msg)
{
    string s;
    cout << msg;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    while (true)
    {
        getline(cin, s);

        bool valid = true;
        for (char c : s)
        {
            if (isdigit(c))
            {
                valid = false;
                break;
            }
        }

        if (valid && !s.empty())
            return s;

        cout << "Invalid name! Name cannot contain numbers. Enter again: ";
    }
}

// Check if ID exists already
bool idExists(int searchID)
{
    ifstream file("example.txt");
    if (!file)
        return false;

    string line;
    while (getline(file, line))
    {
        if (line.empty())
            continue; // skip empty lines

        stringstream ss(line);
        string idStr;
        getline(ss, idStr, ',');

        // remove any spaces from ID
        idStr.erase(remove_if(idStr.begin(), idStr.end(), ::isspace), idStr.end());

        int fileID;
        if (stringstream(idStr) >> fileID)
        {
            if (fileID == searchID)
                return true; // duplicate found
        }
    }
    return false; // no duplicate
}

// Search by Name
void searchByName(Studentsofschool &stu)
{
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string search_name;
    cout << "Enter the name to search: ";
    getline(cin, search_name);

    ifstream file("example.txt");
    if (!file)
    {
        cout << "Error opening file.\n";
        return;
    }

    string detail, id, name, gender, gpa, sec;
    bool found = false;

    while (getline(file, detail))
    {
        stringstream ss(detail);
        getline(ss, id, ',');
        getline(ss, name, ',');
        getline(ss, gender, ',');
        getline(ss, gpa, ',');
        getline(ss, sec, '.');

        if (name == search_name)
        {
            found = true;
            cout << "===============================\n";
            cout << "            Details\n";
            cout << "===============================\n";
            cout << left << setw(10) << "ID" << ": " << id << endl;
            cout << left << setw(10) << "Name" << ": " << name << endl;
            cout << left << setw(10) << "Gender" << ": " << gender << endl;
            cout << left << setw(10) << "GPA" << ": " << gpa << endl;
            cout << left << setw(10) << "Section" << ": " << sec << endl;
            break;
        }
    }

    if (!found)
        cout << "Student not found.\n";
}

// Search by ID
void searchByID(Studentsofschool &stu)
{
    int search_id = getIntInput("Enter the ID to search: ");

    ifstream file("example.txt");
    if (!file)
    {
        cout << "Error opening file.\n";
        return;
    }

    string detail, id, name, gender, gpa, sec;
    bool found = false;

    while (getline(file, detail))
    {
        stringstream ss(detail);
        getline(ss, id, ',');
        getline(ss, name, ',');
        getline(ss, gender, ',');
        getline(ss, gpa, ',');
        getline(ss, sec, '.');

        int id_int;
        stringstream(id) >> id_int;

        if (id_int == search_id)
        {
            found = true;
            cout << "===============================\n";
            cout << "            Details\n";
            cout << "===============================\n";
            cout << left << setw(10) << "ID" << ": " << id << endl;
            cout << left << setw(10) << "Name" << ": " << name << endl;
            cout << left << setw(10) << "Gender" << ": " << gender << endl;
            cout << left << setw(10) << "GPA" << ": " << gpa << endl;
            cout << left << setw(10) << "Section" << ": " << sec << endl;
            break;
        }
    }

    if (!found)
        cout << "ID not found.\n";
}

// Add Student
void addStudent(Studentsofschool &stu)
{
    ofstream file("example.txt", ios::app);
    if (!file)
    {
        cout << "Failed to open file.\n";
        return;
    }

    stu.name = getStringInput("Enter name: ");

    while (true)
    {
        stu.studentID = getIntInput("Enter ID: ");
        if (idExists(stu.studentID))
            cout << "This ID already exists! Enter a different one.\n";
        else
            break;
    }

    stu.gender = getCharInput("Enter Gender (M/F): ");
    stu.gpa = getFloatInput("Enter GPA: ");
    stu.section = getCharInput("Enter section: ");

    file << stu.studentID << "," << stu.name << "," << stu.gender << "," << stu.gpa << "," << stu.section << "." << endl;

    cout << "Student added successfully!\n";
}

// Remove student
void removeStudent(Studentsofschool &stu)
{
    int remove_id = getIntInput("Enter Student ID to delete: ");
    int choice;

    ifstream readstudent("example.txt");
    ofstream temp("temp.text");

    if (!readstudent || !temp)
    {
        cout << "File error.\n";
        return;
    }

    string data, id;
    bool found = false;

    while (getline(readstudent, data))
    {
        stringstream ss(data);
        getline(ss, id, ',');

        int numid;
        stringstream(id) >> numid;

        if (numid == remove_id)
        {
            found = true;
            cout << "Do you really want to remove student? (1.Yes / 2.No): ";

            while (true)
            {
                if (cin >> choice && (choice == 1 || choice == 2))
                    break;
                cout << "Invalid input! Enter 1 or 2: ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }

            if (choice == 2)
                temp << data << endl;
            else
                cout << "Student deleted successfully!\n";
        }
        else
        {
            temp << data << endl;
        }
    }

    readstudent.close();
    temp.close();

    ifstream tempfile("temp.text");
    ofstream updatestudent("example.txt");

    string line;
    while (getline(tempfile, line))
        updatestudent << line << endl;

    tempfile.close();
    updatestudent.close();

    if (!found)
        cout << "Student not found.\n";
}

int main()
{
    Studentsofschool stu;
    int choice;

    do
    {
        cout << "\nOptions:\n";
        cout << "1. Search by Name\n";
        cout << "2. Search by ID\n";
        cout << "3. Add Student\n";
        cout << "4. Remove Student\n";
        cout << "5. Exit\n";

        choice = getIntInput("Enter your choice: ");

        switch (choice)
        {
        case 1:
            searchByName(stu);
            break;
        case 2:
            searchByID(stu);
            break;
        case 3:
            addStudent(stu);
            break;
        case 4:
            removeStudent(stu);
            break;
        case 5:
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid option. Choose between 1–5.\n";
        }

    } while (choice != 5);

    return 0;
}
