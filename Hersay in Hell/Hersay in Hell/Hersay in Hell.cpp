#include <iostream>
#include <string>
#include <chrono>
#include <thread>
#include <atomic>

#include "story.h"
#include "custom.h"
#include "endless.h"

using namespace std;

atomic<bool> skip(false);

void listenForSkip() {
    string s;
    getline(cin, s);
    skip = true;
} //Skip feature, a bit buggy, will make the ascii art malformed

void typeOut(const string& text, int delay = 2) {
    for (size_t i = 0; i < text.size(); i++) {
        if (skip) {
            cout << text.substr(i) << flush;
            return;
        }
        cout << text[i] << flush;
        this_thread::sleep_for(chrono::milliseconds(delay));
    }
} //Types out the ascii art

int main() {

    cout << "\033[31;1m";

    string title = R"(
 _   _                                      _            _   _      _ _      _ _ _ 
| | | | ___  __ _ _ __ ___  __ _ _   _     (_)_ __      | | | | ___| | |    | | | |
| |_| |/ _ \/ _` | '__/ __|/ _` | | | |    | | '_ \     | |_| |/ _ \ | |    | | | |
|  _  |  __/ (_| | |  \__ \ (_| | |_| |    | | | | |    |  _  |  __/ | |    |_|_|_|
|_| |_|\___|\__,_|_|  |___/\__,_|\__, |    |_|_| |_|    |_| |_|\___|_|_|    (_|_|_)
                                 |___/                                             
                                                                                        
)";


    thread skipThread(listenForSkip);

    typeOut(title, 1);

    skipThread.join();

    cout << "\033[0m" << endl;

    string input;

    cout << "Type 'Start', 'Custom', 'Endless' or 'Quit'/'Exit' to end:\n";
    cout << "Press Enter to skip Title Sequence!\n";

    while (input != "quit" && input != "exit") {
        cout << "> ";
        getline(cin, input);

        if (input == "Start") {
            storymain1(); //Goes to story mode
            break;
        }
        else if (input == "Custom") {
            custommain1(); //Goes to custom mode
            break;
        }
        else if (input == "Endless") {
            endless(); //Goes to endless mode
            break;
        }
        else if (input == "quit" || input == "exit") {
            cout << "Goodbye!" << endl;
            exit(0);
        }
        else {
            cout << "Unknown command. Try again." << endl; //Data Valadation 
        }
    }

    return 0;
}
