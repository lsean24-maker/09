#include "code.h"
using namespace std;

int main() {
    vector<string> teams = {"Ravens", "Bills", "Chiefs", "Texans",
                            "49ers", "Cowboys", "Lions", "Buccaneers"};

    string cmd;
    while (true) {
        cout << "Do you want to play a game, modify the roster, or exit the program (game/roster/exit)?\n";
        cout << "> ";
        getline(cin, cmd);
        cmd = trim(cmd);

        if (cmd == "game") {
            playGame(teams);
        }
        else if (cmd == "roster") {
            processRosterCommands();
        }
        else if (cmd == "exit") {
            cout << "Goodbye!\n";
            break;
        }
        else {
            cout << "The command provided is invalid. Please try again.\n\n";
        }
    }
}
