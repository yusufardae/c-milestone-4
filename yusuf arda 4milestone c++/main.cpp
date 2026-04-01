// I confirm that this assignment is my own work. Where I have referred to sources,
// I have provided citations as comments in the code.
//
// Library summary:
// - iostream  : used for screen input/output operations with cin and cout.
// - fstream   : used to read from and write to the text file that stores friend data.
// - vector    : used to keep a dynamic list of Friend objects in memory.
// - string    : used for text values such as name and surname, and while splitting lines.
// - iomanip   : used for output formatting, especially setprecision for BMI values.
//
// Program summary:
// This program works like a small friend database. It loads data from "friends.txt"
// at the beginning, lets the user list/add/delete/update/search friends from a menu,
// calculates BMI values when requested, and saves changes back to the file.

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

// This struct represents one friend's full record.
// Each object created from this struct stores the data of one person in the database.
struct Friend
{
    string name;
    string surname;
    int age;
    double height;
    double weight;
    int grade;
};

// This function separates one line from the file into smaller pieces using '|'.
// Example:
// "Ali|Yilmaz|20|1.75|70|85" becomes 6 separate strings.
// The returned vector is later used to fill a Friend object field by field.
vector<string> splitData(string line)
{
    vector<string> parts;   // stores each value found between two '|' characters
    string temp = "";       // temporarily builds the current piece character by character

    for (int i = 0; i < line.length(); i++)
    {
        // When the separator is reached, the current text is complete
        // and can be pushed into the vector.
        if (line[i] == '|')
        {
            parts.push_back(temp);
            temp = "";
        }
        else
        {
            // If the current character is not a separator, keep building
            // the current field.
            temp += line[i];
        }
    }

    // The loop ends without another '|', so the last part must be added manually.
    parts.push_back(temp);
    return parts;
}

// This function loads all previously saved friend records from "friends.txt".
// Every valid line in the file is converted into one Friend object and appended
// to the friends vector so the program can use that data during runtime.
void readFile(vector<Friend>& friends)
{
    ifstream file("friends.txt");
    string line;

    // If the file does not exist yet, the program does not stop.
    // It simply informs the user and continues with an empty database.
    if (!file.is_open())
    {
        cout << "File could not be opened. A new file will be created when data is saved." << endl;
        return;
    }

    // Read the file one line at a time so that each line can be processed
    // as a separate friend record.
    while (getline(file, line))
    {
        // Empty lines are ignored so they do not create invalid records.
        if (line == "")
        {
            continue;
        }

        vector<string> info = splitData(line);

        // A correct record must contain exactly 6 values:
        // name, surname, age, height, weight, and grade.
        // If the line does not match this structure, it is ignored.
        if (info.size() == 6)
        {
            Friend f;

            // Convert text values from the file into the proper data types
            // and place them into the related fields of the Friend object.
            f.name = info[0];
            f.surname = info[1];
            f.age = stoi(info[2]);
            f.height = stod(info[3]);
            f.weight = stod(info[4]);
            f.grade = stoi(info[5]);

            // Store the fully prepared record in the main vector.
            friends.push_back(f);
        }
    }

    file.close(); // closes the input file after all records are loaded
}

// This function writes the current state of the friends vector back into the file.
// It overwrites the old file content and saves every friend in the same '|'-separated
// format so the program can read it again next time it starts.
void saveFile(vector<Friend>& friends)
{
    ofstream file("friends.txt");

    // Write each friend as one line in the text file.
    for (int i = 0; i < friends.size(); i++)
    {
        file << friends[i].name << "|"
             << friends[i].surname << "|"
             << friends[i].age << "|"
             << friends[i].height << "|"
             << friends[i].weight << "|"
             << friends[i].grade;

        // Avoid writing an extra blank line after the last record.
        if (i != friends.size() - 1)
        {
            file << endl;
        }
    }

    file.close(); // closes the output file after saving all records
}

// This function calculates Body Mass Index (BMI) for one friend.
// Formula: BMI = weight / (height * height)
// Weight is expected in kilograms and height in meters.
double calculateBMI(Friend person)
{
    // Height must be positive; otherwise BMI cannot be calculated safely.
    if (person.height <= 0)
    {
        return 0;
    }

    return person.weight / (person.height * person.height);
}

// This function prints every friend currently stored in the vector.
// It is used both for normal listing and for showing search results.
void showFriends(vector<Friend> friends)
{
    // If there are no records, inform the user instead of printing headers.
    if (friends.size() == 0)
    {
        cout << "\nNo friends found in the database." << endl;
        return;
    }

    cout << "\nFriends in database" << endl;
    cout << "===================" << endl;

    // Print each friend's details in a numbered and readable format.
    for (int i = 0; i < friends.size(); i++)
    {
        cout << "\nFriend " << i + 1 << endl;
        cout << "Name    : " << friends[i].name << endl;
        cout << "Surname : " << friends[i].surname << endl;
        cout << "Age     : " << friends[i].age << endl;
        cout << "Height  : " << friends[i].height << endl;
        cout << "Weight  : " << friends[i].weight << endl;
        cout << "Grade   : " << friends[i].grade << endl;
        cout << "--------------------" << endl;
    }

    // At the end, show how many records were displayed in total.
    cout << "\nTotal number of friends: " << friends.size() << endl;
}

// This function asks the user for a new friend's information,
// stores that information in the vector, and immediately saves it to the file.
void addFriend(vector<Friend>& friends)
{
    Friend newFriend; // temporary object that will hold the new user's input

    cout << "\nEnter new friend's details" << endl;
    cout << "Name: ";
    cin >> newFriend.name;

    cout << "Surname: ";
    cin >> newFriend.surname;

    cout << "Age: ";
    cin >> newFriend.age;

    cout << "Height (in meters): ";
    cin >> newFriend.height;

    cout << "Weight (in kg): ";
    cin >> newFriend.weight;

    cout << "Grade: ";
    cin >> newFriend.grade;

    // After all values are entered, append the new record to the list.
    friends.push_back(newFriend);

    // Save immediately so the added friend is not lost when the program closes.
    saveFile(friends);

    cout << "\nFriend added successfully." << endl;
}

// This function removes one friend chosen by the user.
// It first shows the list, then asks for the friend number, validates it,
// deletes that record from the vector, and saves the updated list.
void deleteFriend(vector<Friend>& friends)
{
    // Deletion is not possible if the database is currently empty.
    if (friends.size() == 0)
    {
        cout << "\nThere are no friends to delete." << endl;
        return;
    }

    // Show the current list so the user can choose by number.
    showFriends(friends);

    int number;
    cout << "\nEnter the friend number you want to delete: ";
    cin >> number;

    // The number must match an existing index in the displayed list.
    if (number < 1 || number > friends.size())
    {
        cout << "Invalid friend number." << endl;
        return;
    }

    // Inform the user which record is about to be removed.
    cout << friends[number - 1].name << " " << friends[number - 1].surname << " was removed." << endl;

    // erase removes the selected element and shifts later elements left.
    friends.erase(friends.begin() + (number - 1));

    // Save the new state so the deleted record is also removed from the file.
    saveFile(friends);
}

// This function lets the user overwrite the information of one existing friend.
// The current values are shown in parentheses to remind the user which record
// is being edited, then the updated vector is saved to the file.
void updateFriend(vector<Friend>& friends)
{
    // Updating is not possible when there are no records.
    if (friends.size() == 0)
    {
        cout << "\nThere are no friends to update." << endl;
        return;
    }

    // Display the full list first so the user can choose the correct record.
    showFriends(friends);

    int number;
    cout << "\nEnter the friend number you want to update: ";
    cin >> number;

    // Only valid displayed numbers are accepted.
    if (number < 1 || number > friends.size())
    {
        cout << "Invalid friend number." << endl;
        return;
    }

    // A reference is used so the selected element in the vector is edited directly.
    Friend& f = friends[number - 1];

    cout << "\nEnter new information for this friend" << endl;
    cout << "Name (" << f.name << "): ";
    cin >> f.name;

    cout << "Surname (" << f.surname << "): ";
    cin >> f.surname;

    cout << "Age (" << f.age << "): ";
    cin >> f.age;

    cout << "Height in meters (" << f.height << "): ";
    cin >> f.height;

    cout << "Weight in kg (" << f.weight << "): ";
    cin >> f.weight;

    cout << "Grade (" << f.grade << "): ";
    cin >> f.grade;

    // Save the modified information immediately after editing.
    saveFile(friends);

    cout << "\nFriend information updated." << endl;
}

// This function calculates and prints the BMI of every friend in the database.
// The output is formatted to 2 decimal places for easier reading.
void showBMI(vector<Friend> friends)
{
    // If the vector is empty, there is nothing to calculate.
    if (friends.size() == 0)
    {
        cout << "\nNo friends found in the database." << endl;
        return;
    }

    cout << "\nBMI Results" << endl;
    cout << "===========" << endl;

    // Calculate BMI one by one and print the result next to the person's name.
    for (int i = 0; i < friends.size(); i++)
    {
        double bmi = calculateBMI(friends[i]);

        cout << friends[i].name << " " << friends[i].surname
             << " -> BMI: " << fixed << setprecision(2) << bmi << endl;
    }
}

// This helper function checks whether one friend satisfies every active search rule.
// Only the criteria marked with the "use..." booleans are tested.
// If one active criterion fails, the function returns false immediately.
bool matchesCriteria(Friend f, bool useName, string nameValue,
                     bool useSurname, string surnameValue,
                     bool useAge, int ageValue,
                     bool useHeight, double heightValue,
                     bool useWeight, double weightValue,
                     bool useGrade, int gradeValue)
{
    if (useName && f.name != nameValue)
    {
        return false;
    }

    if (useSurname && f.surname != surnameValue)
    {
        return false;
    }

    if (useAge && f.age != ageValue)
    {
        return false;
    }

    if (useHeight && f.height != heightValue)
    {
        return false;
    }

    if (useWeight && f.weight != weightValue)
    {
        return false;
    }

    if (useGrade && f.grade != gradeValue)
    {
        return false;
    }

    return true;
}

// This function performs a flexible search.
// The user can search with one criterion or combine multiple criteria,
// and only friends matching all selected values are collected into results.
void searchFriends(vector<Friend> friends)
{
    if (friends.size() == 0)
    {
        cout << "\nNo friends found in the database." << endl;
        return;
    }

    bool useName = false;
    bool useSurname = false;
    bool useAge = false;
    bool useHeight = false;
    bool useWeight = false;
    bool useGrade = false;

    string nameValue = "";
    string surnameValue = "";
    int ageValue = 0;
    double heightValue = 0;
    double weightValue = 0;
    int gradeValue = 0;

    char answer;

    cout << "\nSEARCH FRIENDS" << endl;
    cout << "==============" << endl;
    cout << "Choose which criteria you want to use." << endl;

    cout << "Search by name? (y/n): ";
    cin >> answer;
    if (answer == 'y' || answer == 'Y')
    {
        useName = true;
        cout << "Enter name: ";
        cin >> nameValue;
    }

    cout << "Search by surname? (y/n): ";
    cin >> answer;
    if (answer == 'y' || answer == 'Y')
    {
        useSurname = true;
        cout << "Enter surname: ";
        cin >> surnameValue;
    }

    cout << "Search by age? (y/n): ";
    cin >> answer;
    if (answer == 'y' || answer == 'Y')
    {
        useAge = true;
        cout << "Enter age: ";
        cin >> ageValue;
    }

    cout << "Search by height? (y/n): ";
    cin >> answer;
    if (answer == 'y' || answer == 'Y')
    {
        useHeight = true;
        cout << "Enter height: ";
        cin >> heightValue;
    }

    cout << "Search by weight? (y/n): ";
    cin >> answer;
    if (answer == 'y' || answer == 'Y')
    {
        useWeight = true;
        cout << "Enter weight: ";
        cin >> weightValue;
    }

    cout << "Search by grade? (y/n): ";
    cin >> answer;
    if (answer == 'y' || answer == 'Y')
    {
        useGrade = true;
        cout << "Enter grade: ";
        cin >> gradeValue;
    }

    // Searching without any selected criterion would match everything,
    // so the user is warned and the function ends early.
    if (!useName && !useSurname && !useAge && !useHeight && !useWeight && !useGrade)
    {
        cout << "\nNo search criteria selected." << endl;
        return;
    }

    vector<Friend> results;

    // Test every stored friend against the selected criteria.
    for (int i = 0; i < friends.size(); i++)
    {
        if (matchesCriteria(friends[i], useName, nameValue,
                            useSurname, surnameValue,
                            useAge, ageValue,
                            useHeight, heightValue,
                            useWeight, weightValue,
                            useGrade, gradeValue))
        {
            results.push_back(friends[i]);
        }
    }

    // After the search finishes, print either a message or the matching records.
    if (results.size() == 0)
    {
        cout << "\nNo matching friends found." << endl;
    }
    else
    {
        cout << "\nSearch completed. Matching friends:" << endl;
        showFriends(results);
    }
}

// This function prints the main menu so the user can choose an action.
// It is called repeatedly inside the main loop.
void showMenu()
{
    cout << "\n===== FRIEND DATABASE MENU =====" << endl;
    cout << "1. List all friends" << endl;
    cout << "2. Add a friend" << endl;
    cout << "3. Delete a friend" << endl;
    cout << "4. Update a friend" << endl;
    cout << "5. Show BMI of all friends" << endl;
    cout << "6. Search friends" << endl;
    cout << "7. Exit" << endl;
    cout << "Choose an option: ";
}

int main()
{
    vector<Friend> friends; // main in-memory list that keeps all friend records
    int choice;             // stores the menu option chosen by the user

    // Load any previously saved data before showing the menu.
    readFile(friends);

    do
    {
        showMenu();
        cin >> choice;

        // Run the related function according to the chosen menu option.
        if (choice == 1)
        {
            showFriends(friends);
        }
        else if (choice == 2)
        {
            addFriend(friends);
        }
        else if (choice == 3)
        {
            deleteFriend(friends);
        }
        else if (choice == 4)
        {
            updateFriend(friends);
        }
        else if (choice == 5)
        {
            showBMI(friends);
        }
        else if (choice == 6)
        {
            searchFriends(friends);
        }
        else if (choice == 7)
        {
            cout << "Program closed." << endl;
        }
        else
        {
            cout << "Wrong choice. Please try again." << endl;
        }

    } while (choice != 7); // keep running until the user chooses the exit option

    return 0;
}
