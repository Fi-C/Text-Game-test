#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <algorithm>
#include <limits>
using namespace std;

//Variavle Declarations
string stForename, stSurname, stDescription;
string stSins, stVirtues, stFate;
int stNumSins = 0, stNumVirtues = 0;
int stLives = 5;
int stCaseCount = 1;

const string ST_SINS_LIST[7] = { "Pride","Greed","Lust","Envy","Gluttony","Wrath","Sloth" }; //Array of Sins
const string ST_VIRTUES_LIST[7] = { "Humility","Charity","Chastity","Gratitude","Temperance","Patience","Diligence" }; //Array of Virtues

int mission1();
int mission2();
int mission3();
int mission4();
int mission5();
int mission6();
int mission7();
int mission8();
int mission9();

//Getting Ints (Used for Sins & Virtues)
int stGetInt(int min, int max) {
    int x;
    while (true) {
        if (cin >> x && x >= min && x <= max) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter a number between " << min << " and " << max << ": ";
    }
}

//Gets strings to present cases
string stGetLine() {
    string s;
    getline(cin, s);
    return s;
}

//Helps with spacing and formatting strings
vector<string> splitAndTrim(string input) {
    vector<string> result;
    string token;
    stringstream ss(input);
    while (getline(ss, token, ',')) {
        token.erase(0, token.find_first_not_of(" \t\n\r\f\v"));
        token.erase(token.find_last_not_of(" \t\n\r\f\v") + 1);
        if (!token.empty()) result.push_back(token);
    }
    return result;
}

bool listsEqual(vector<string> a, vector<string> b) {
    sort(a.begin(), a.end());
    sort(b.begin(), b.end());
    return a == b;
}

//Code to switch to missions
void nextMission() {
    stCaseCount++;
    if (stCaseCount == 2) mission2();
    else if (stCaseCount == 3) mission3();
    else if (stCaseCount == 4) mission4();
    else if (stCaseCount == 5) mission5();
    else if (stCaseCount == 6) mission6();
    else if (stCaseCount == 7) mission7();
    else if (stCaseCount == 8) mission8();
    else if (stCaseCount == 9) mission9();
    else {
        cout << "\nYou completed all missions! You're a winner!\n";
        exit(0);
    }
}
//Mission Template
void playMission() {
    while (stLives > 0) {
        cout << "\n--- CHARACTER PROFILE ---\n";
        cout << "Name: " << stForename << " " << stSurname << endl;
        cout << "Description: " << stDescription << endl;

        cout << "\nHow many sins?\n> ";
        int guessSins = stGetInt(0, 7);
        if (guessSins != stNumSins) { stLives--; cout << "Wrong. Lives left: " << stLives << endl; continue; }

        if (stNumSins > 0) {
            cout << "\nSelect sins (comma-separated):\n";
            for (int i = 0; i < 7; i++) cout << i + 1 << ": " << ST_SINS_LIST[i] << endl;
            cout << "> ";
            string line = stGetLine();
            vector<string> guessedList;
            for (int i = 0; i < 7; i++) if (line.find(to_string(i + 1)) != string::npos) guessedList.push_back(ST_SINS_LIST[i]);
            vector<string> actualList = splitAndTrim(stSins);
            if (!listsEqual(guessedList, actualList)) { stLives--; cout << "Wrong. Lives left: " << stLives << endl; continue; }
        }

        cout << "\nHow many virtues?\n> ";
        int guessVirtues = stGetInt(0, 7);
        if (guessVirtues != stNumVirtues) { stLives--; cout << "Wrong. Lives left: " << stLives << endl; continue; }

        if (stNumVirtues > 0) {
            cout << "\nSelect virtues (comma-separated):\n";
            for (int i = 0; i < 7; i++) cout << i + 1 << ": " << ST_VIRTUES_LIST[i] << endl;
            cout << "> ";
            string line = stGetLine();
            vector<string> guessedList;
            for (int i = 0; i < 7; i++) if (line.find(to_string(i + 1)) != string::npos) guessedList.push_back(ST_VIRTUES_LIST[i]);
            vector<string> actualList = splitAndTrim(stVirtues);
            if (!listsEqual(guessedList, actualList)) { stLives--; cout << "Wrong. Lives left: " << stLives << endl; continue; }
        }

        cout << "\nHeaven, Hell, or Purgatory?\n> ";
        string guessFate = stGetLine();
        for (char& c : guessFate) c = tolower(c);
        string fateLower = stFate;
        for (char& c : fateLower) c = tolower(c);
        if (guessFate == fateLower) { cout << "\nCorrect!\n"; nextMission(); return; }

        stLives--;
        cout << "Wrong. Lives left: " << stLives << endl;
    }
    cout << "\nGame Over! Correct answer: " << stFate << endl;
    exit(0);
}

int chooseDifficulty() { //Difficulty selection
    cout << "Select difficulty:\n";
    cout << "1: Easy (10 lives)\n";
    cout << "2: Normal (5 lives)\n";
    cout << "3: Hard (3 lives)\n";
    cout << "4: Devilish! (1 Life)\n";
    cout << "5: Heavenly! (99 Lives)\n";
    cout << "> ";

    int choice = stGetInt(1, 5); //Prevents higher or lower Ints

    switch (choice) {
    case 1: return 10; 
    case 2: return 5;  
    case 3: return 3;  
    case 4: return 1;
    case 5: return 99;
    default: return 5;
    }
}

int storymain1() {
    string x;

    cout << "\033[31;1m";

    cout << R"(

Welcome to the afterlife! When you die you will go to either Heaven, Purgatory or Hell! 
But who gets to decide that? That's where YOU come in! 

You are a trained lawyer who must decide whether or not a person goes to Hell, Heaven or Purgatory. You must state which sins or virtues they have:

List of Sins:

1: Pride
2: Greed 
3: Lust 
4: Envy
5: Gluttony
6: Wrath
7: Sloth

List of Virtues

1: Humility
2: Charity
3: Chastity
4: Gratitude
5: Temperance
6: Patience
7: Diligence 

If the person does not exhibit any notable qualities or have the equal number of sins or virtues, they will be sent to purgatory for reassessment.
)";

    cout << R"(

Type "Begin" to start Judging!
)";

    cout << "\n> ";
    cin >> x;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (x == "Begin" || x == "begin") {
 
        stLives = chooseDifficulty();
        cout << "\nYou have " << stLives << " lives.\n";
        mission1();
    }

    return 0;
}

int mission1() {
    stForename = "Daniel"; stSurname = "Harper"; stDescription = "A benevolent yet egotistical banker accused of exploiting clients.";
    stNumSins = 2; stSins = "Pride, Greed"; stNumVirtues = 1; stVirtues = "Gratitude";
    stFate = "Hell";
    cout << "\n====== Case 1 ======\n"; playMission(); return 0;
}

int mission2() {
    stForename = "Maria"; stSurname = "Lopez"; stDescription = "A kind-hearted but lazy nurse who falsified medical records.";
    stNumSins = 1; stSins = "Sloth"; stNumVirtues = 2; stVirtues = "Charity, Patience";
    stFate = "Heaven";
    cout << "\n====== Case 2 ======\n"; playMission(); return 0;
}

int mission3() {
    stForename = "Clara"; stSurname = "Knight"; stDescription = "A famous influencer who donates often, but manipulates fans.";
    stNumSins = 2; stSins = "Pride, Greed"; stNumVirtues = 1; stVirtues = "Charity";
    stFate = "Hell";
    cout << "\n====== Case 3 ======\n"; playMission(); return 0;
}

int mission4() {
    stForename = "Ethan"; stSurname = "Rhodes"; stDescription = "A reclusive programmer who has never harmed anyone.";
    stNumSins = 0; stSins = ""; stNumVirtues = 0; stVirtues = "";
    stFate = "Purgatory";
    cout << "\n====== Case 4 ======\n"; playMission(); return 0;
}

int mission5() {
    stForename = "Olivia"; stSurname = "Bennett"; stDescription = "A teacher who inspired students but envied peers.";
    stNumSins = 1; stSins = "Envy"; stNumVirtues = 2; stVirtues = "Charity, Diligence";
    stFate = "Heaven";
    cout << "\n====== Case 5 ======\n"; playMission(); return 0;
}

int mission6() {
    stForename = "Marcus"; stSurname = "Dawson"; stDescription = "A soldier who protected civilians but struggled with violent outbursts.";
    stNumSins = 1; stSins = "Wrath"; stNumVirtues = 1; stVirtues = "Diligence";
    stFate = "Purgatory";
    cout << "\n====== Case 6 ======\n"; playMission(); return 0;
}

int mission7() {
    stForename = "Jasmine"; stSurname = "Rivera"; stDescription = "A scam artist who stole millions but funded an orphanage.";
    stNumSins = 2; stSins = "Greed, Pride"; stNumVirtues = 1; stVirtues = "Charity";
    stFate = "Hell";
    cout << "\n====== Case 7 ======\n"; playMission(); return 0;
}

int mission8() {
    stForename = "Noah"; stSurname = "Patel"; stDescription = "A brilliant surgeon who saved lives but acted arrogantly.";
    stNumSins = 1; stSins = "Pride"; stNumVirtues = 2; stVirtues = "Charity, Diligence";
    stFate = "Heaven";
    cout << "\n====== Case 8 ======\n"; playMission(); return 0;
}

int mission9() {
    stForename = "Layla"; stSurname = "Smith"; stDescription = "A modest librarian who helped people whenever she could.";
    stNumSins = 0; stSins = ""; stNumVirtues = 3; stVirtues = "Charity, Gratitude, Patience";
    stFate = "Heaven";
    cout << "\n====== Case 9 ======\n"; playMission(); return 0;
}


