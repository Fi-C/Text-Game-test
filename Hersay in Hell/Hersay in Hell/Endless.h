#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

int endless() {
    cout << "\033[31;1m";

    cout << R"(
 _____           _ _               
| ____|_ __   __| | | ___  ___ ___ 
|  _| | '_ \ / _` | |/ _ \/ __/ __|
| |___| | | | (_| | |  __/\__ \__ \
|_____|_| |_|\__,_|_|\___||___/___/
Welcome to Endless mode! Here the game will generate cases until you fail! Good luck and Judge wisely... Good luck!
)";

    srand(static_cast<unsigned>(time(0)));

    vector<string> firstNames = { "Aiden", "Maria", "Luther", "Sophia", "Noah", "Lucia", "Gabe", "Aria", "Victor", "Eve", "Elias", "Isla", "Damien", "Clara", "Felix", "Nina", "Jonah", "Selene", "Kai", "Maya" }; //String of ForeNames
    vector<string> lastNames = { "Reed", "Vale", "Dusk", "Hollow", "Gray", "Frost", "Thorne", "Bright", "Nova", "Cline", "Ashford", "Blackwood", "Raven", "Stone", "Winter", "Cross", "Hawke", "Storm", "Lark", "Voss" }; //String of Surenames

    vector<string> descriptions = {
        "was a kind teacher who helped orphans.",
        "was a greedy banker who scammed their clients.",
        "was a lonely artist searching for meaning.",
        "led a double life as a priest and a thief.",
        "was a scientist obsessed with perfection.",
        "was a loyal soldier who regretted their orders.",
        "was a poet who inspired thousands.",
        "was a hacker who leaked government secrets.",
        "was a celebrity that secretly gave to charity.",
        "was a ruler who destroyed their own kingdom.",
        "was a devoted nurse who saved countless lives.",
        "was a manipulative politician who lied for power.",
        "was a wanderer who helped communities in need.",
        "was a corrupt judge who accepted bribes.",
        "was a monk who spread peace and knowledge.",
        "was a mercenary who betrayed allies.",
        "was a philanthropist funding schools and hospitals.",
        "was an arsonist burning down innocent homes.",
        "was a guardian protecting ancient secrets.",
        "was a pirate preying on the helpless."
    }; //String of Descriptions

    vector<string> descriptionFates = {
        "Heaven", "Hell", "Purgatory", "Hell", "Purgatory",
        "Heaven", "Heaven", "Hell", "Heaven", "Hell",
        "Heaven", "Hell", "Heaven", "Hell", "Heaven",
        "Hell", "Heaven", "Hell", "Heaven", "Hell"
    }; //String of fates, tied to each description



    int lives = 1;
    int caseCount = 1;
    string input;

    while (lives > 0) {
        cout << "\n---------------------------\n";
        cout << "Case #" << caseCount << endl;

        int descIndex = rand() % descriptions.size();
        string name = firstNames[rand() % firstNames.size()] + " " + lastNames[rand() % lastNames.size()];
        string desc = descriptions[descIndex];
        string fate = descriptionFates[descIndex];

        cout << "\nSoul: " << name << " " << desc << endl;

        cout << "\nWhere should they go? (Heaven / Hell / Purgatory or 'quit' to stop)\n> ";
        getline(cin, input);

        if (input == "quit" || input == "Quit") {
            cout << "\nYou close the Book of Judgement...\n";
            break;
        }

        if ((input == "Heaven" && fate == "Heaven") || (input == "Hell" && fate == "Hell") || (input == "Purgatory" && fate == "Purgatory")) {
            cout << "\n Correct!\n";
        }
        else {
            cout << "\n Incorrect! Correct fate: " << fate << ".\n";
            lives--;
            cout << "Lives remaining: " << lives << endl;
        }

        caseCount++;
    }

    cout << "\n The One Above All has lost faith in your judgment.\n";
    cout << "Endless Mode concluded.\n";
    return 0;
}
