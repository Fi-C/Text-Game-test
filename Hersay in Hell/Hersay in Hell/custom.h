#include <iostream>
#include <string>
#include <fstream>
#include <limits>
#include <sstream>
using namespace std;

string Forename, Surname, Description;
string Sins, Virtues, Fate;
string input;
int NumSins = 0, NumVirtues = 0;
int RevealMode = 1;

//Variable declartations
int custommake();
int custommplay();
int saveCase();
int loadCase();
int deleteCase();
int listCases();

int getIntInput(int min, int max) {
    int value;
    while (true) {
        if (cin >> value && value >= min && value <= max) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Please enter a number between " << min << " and " << max << ": ";
    }
}

string getLineInput() {
    string line;
    getline(cin, line);
    return line;
}

int custommain1() {
    cout << "\033[31;1m";
    cout << R"(
  ____          _                  
 / ___|   _ ___| |_ ___  _ __ ___  
| |  | | | / __| __/ _ \| '_ ` _ \ 
| |__| |_| \__ \ || (_) | | | | | |
 \____\__,_|___/\__\___/|_| |_| |_|

Welcome to Custom! Here you can create your own case! Let's begin!

Type:
 - create: Make a new case
 - load: Load a saved case
 - delete: Delete a saved case
 - list: View all saved cases
)";
    cout << "\n> ";
    getline(cin, input);

    if (input == "create" || input == "Create") custommake();
    else if (input == "delete" || input == "Delete") deleteCase();
    else if (input == "load" || input == "Load") loadCase();
    else if (input == "list" || input == "List") listCases();
    return 0;
}

int custommake() {
    const string SINS_LIST[7] = { "Pride","Greed","Lust","Envy","Gluttony","Wrath","Sloth" };
    const string VIRTUES_LIST[7] = { "Humility","Charity","Chastity","Gratitude","Temperance","Patience","Diligence" };

    Sins.clear();
    Virtues.clear();
    NumSins = 0;
    NumVirtues = 0;

    cout << "\nChoose attributes:\n1. Both\n2. Only sins\n3. Only virtues\n> ";
    int choice = getIntInput(1, 3);

    cout << "\nEnter first name: ";
    Forename = getLineInput();
    cout << "Enter surname: ";
    Surname = getLineInput();
    cout << "Describe the person: ";
    Description = getLineInput();

    if (choice == 1 || choice == 2) {
        cout << "How many sins (0-7)? ";
        NumSins = getIntInput(0, 7);

        if (NumSins > 0) {
            cout << "\nSelect sins (comma-separated):\n";
            for (int i = 0; i < 7; i++) cout << i + 1 << ": " << SINS_LIST[i] << endl;

            cout << "> ";
            string line = getLineInput();

            stringstream ss(line);
            string token;
            while (getline(ss, token, ',')) {
                int s = stoi(token);
                if (s >= 1 && s <= 7) {
                    if (!Sins.empty()) Sins += ", ";
                    Sins += SINS_LIST[s - 1];
                }
            }
        }
    }

    if (choice == 1 || choice == 3) {
        cout << "How many virtues (0-7)? ";
        NumVirtues = getIntInput(0, 7);

        if (NumVirtues > 0) {
            cout << "\nSelect virtues (comma-separated):\n";
            for (int i = 0; i < 7; i++) cout << i + 1 << ": " << VIRTUES_LIST[i] << endl;

            cout << "> ";
            string line = getLineInput();

            stringstream ss(line);
            string token;
            while (getline(ss, token, ',')) {
                int v = stoi(token);
                if (v >= 1 && v <= 7) {
                    if (!Virtues.empty()) Virtues += ", ";
                    Virtues += VIRTUES_LIST[v - 1];
                }
            }
        }
    }

    if (NumVirtues > NumSins) Fate = "Heaven";
    else if (NumSins > NumVirtues) Fate = "Hell";
    else Fate = "Purgatory";

    cout << "\nSave this case? (yes/no)\n> ";
    string ans = getLineInput();
    for (char& c : ans) c = tolower(c);

    if (ans == "yes") saveCase();

    cout << "\nType Begin to judge your character.\n> ";
    while (true) {
        input = getLineInput();
        if (input == "Begin" || input == "begin") {
            custommplay();
            break;
        }
        cout << "Type Begin.\n> ";
    }
    return 0;
}

int custommplay() {
    int lives = 5;
    const string SINS_LIST[7] = { "Pride","Greed","Lust","Envy","Gluttony","Wrath","Sloth" };
    const string VIRTUES_LIST[7] = { "Humility","Charity","Chastity","Gratitude","Temperance","Patience","Diligence" };

    cout << "\nReveal sins/virtues or keep them hidden?\n1. Reveal\n2. Hide\n> ";
    RevealMode = getIntInput(1, 2);

    cout << "\n====== Custom Case ======\n";

    while (lives > 0) {
        cout << "\n--- CHARACTER PROFILE ---\n";
        cout << "Name: " << Forename << " " << Surname << endl;
        cout << "Description: " << Description << endl;

        if (RevealMode == 1) {
            if (!Sins.empty()) cout << "Sins: " << Sins << endl;
            if (!Virtues.empty()) cout << "Virtues: " << Virtues << endl;
        }
        else {
            cout << "(Attributes Hidden)\n";

            cout << "\nHow many sins do they have?\n> ";
            int guessSins = getIntInput(0, 7);
            if (guessSins != NumSins) {
                lives--;
                cout << "Wrong number of sins. Lives left: " << lives << endl;
                continue;
            }

            if (NumSins > 0) {
                cout << "\nSelect sins (comma-separated):\n";
                for (int i = 0; i < 7; i++) cout << i + 1 << ": " << SINS_LIST[i] << endl;

                cout << "> ";
                string line = getLineInput();

                stringstream ss(line);
                string token;
                string guessedSins = "";
                while (getline(ss, token, ',')) {
                    int s = stoi(token);
                    if (s >= 1 && s <= 7) {
                        if (!guessedSins.empty()) guessedSins += ", ";
                        guessedSins += SINS_LIST[s - 1];
                    }
                }

                if (guessedSins != Sins) {
                    lives--;
                    cout << "Incorrect sins. Lives left: " << lives << endl;
                    continue;
                }
            }

            cout << "\nHow many virtues do they have?\n> ";
            int guessVirtues = getIntInput(0, 7);
            if (guessVirtues != NumVirtues) {
                lives--;
                cout << "Wrong number of virtues. Lives left: " << lives << endl;
                continue;
            }

            if (NumVirtues > 0) {
                cout << "\nSelect virtues (comma-separated):\n";
                for (int i = 0; i < 7; i++) cout << i + 1 << ": " << VIRTUES_LIST[i] << endl;

                cout << "> ";
                string line = getLineInput();

                stringstream ss(line);
                string token;
                string guessedVirtues = "";
                while (getline(ss, token, ',')) {
                    int v = stoi(token);
                    if (v >= 1 && v <= 7) {
                        if (!guessedVirtues.empty()) guessedVirtues += ", ";
                        guessedVirtues += VIRTUES_LIST[v - 1];
                    }
                }

                if (guessedVirtues != Virtues) {
                    lives--;
                    cout << "Incorrect virtues. Lives left: " << lives << endl;
                    continue;
                }
            }
        }

        cout << "\nHeaven, Hell, or Purgatory?\n> ";
        string guessFate = getLineInput();
        for (char& c : guessFate) c = tolower(c);

        string fateLower = Fate;
        for (char& c : fateLower) c = tolower(c);

        if (guessFate == fateLower) {
            cout << "\nCorrect! They belong in " << Fate << "!\nYou win!\n";
            return 0;
        }

        lives--;
        cout << "Wrong fate. Lives left: " << lives << endl;
    }

    cout << "\nGame Over!\nCorrect answer was: " << Fate << endl;
    return 0;
}

int saveCase() {
    ofstream file("cases.txt", ios::app);
    if (!file.is_open()) { cout << "Error saving.\n"; return 0; }

    file << Forename << "|" << Surname << "|" << Description << "|"
        << Sins << "|" << Virtues << "|"
        << NumSins << "|" << NumVirtues << "|" << Fate << "\n";

    file.close();
    cout << "Case saved.\n";
    return 0;
}

int listCases() {
    ifstream file("cases.txt");
    if (!file.is_open()) {
        cout << "\nNo saved cases.\n";
        return 0;
    }

    cout << "\n=== Saved Cases ===\n";
    string line;
    int index = 1;

    while (getline(file, line)) {
        size_t pos = line.find('|');
        if (pos != string::npos)
            cout << index++ << ". " << line.substr(0, pos) << endl;
    }

    if (index == 1) cout << "(Empty)\n";
    file.close();
    return 0;
}

int loadCase() {
    ifstream file("cases.txt");
    if (!file.is_open()) {
        cout << "\nNo saved cases to load.\n";
        return 0;
    }

    cout << "\nEnter case number:\n";
    listCases();
    cout << "> ";
    int choice = getIntInput(1, 1000);

    file.clear();
    file.seekg(0, ios::beg);

    string line;
    int index = 1;

    while (getline(file, line)) {
        if (index == choice) {
            size_t pos = 0, nextPos;

            auto nextField = [&](string& out) {
                nextPos = line.find('|', pos);
                out = line.substr(pos, nextPos - pos);
                pos = nextPos + 1;
                };

            string sinsCount, virtuesCount;

            nextField(Forename);
            nextField(Surname);
            nextField(Description);
            nextField(Sins);
            nextField(Virtues);
            nextField(sinsCount);
            nextField(virtuesCount);
            nextField(Fate);

            NumSins = stoi(sinsCount);
            NumVirtues = stoi(virtuesCount);

            cout << "\nCase loaded.\n";
            custommplay();
            return 0;
        }
        index++;
    }

    cout << "\nInvalid number.\n";
    return 0;
}

int deleteCase() {
    ifstream file("cases.txt");
    if (!file.is_open()) {
        cout << "\nNo saved cases.\n";
        return 0;
    }

    cout << "\nEnter case number to delete:\n";
    listCases();
    cout << "> ";
    int choice = getIntInput(1, 1000);

    file.clear();
    file.seekg(0, ios::beg);

    string line, newContent;
    int index = 1;

    while (getline(file, line)) {
        if (index != choice)
            newContent += line + "\n";
        index++;
    }

    file.close();

    if (choice <= 0 || choice >= index) {
        cout << "\nInvalid number.\n";
        return 0;
    }

    ofstream out("cases.txt", ios::trunc);
    out << newContent;
    out.close();

    cout << "\nCase deleted.\n";
    return 0;
}
