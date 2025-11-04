#include "code.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <vector>
#include <string>
#include <algorithm>
#include <random>
using namespace std;

// --- Stub for autograder linking (from Assignment 07) ---
void runPossession(Team* home, Team* away, Scoreboard* board) {
    board->homeScore = 0;
    board->awayScore = 0;
}

// --- ENUM CLASS ERROR IMPLEMENTATION ---
enum class Error { SUCCESS, INVALID, MISSING, UNAVAILABLE, NUM_ERRORS };

// --- Helper: Convert position string to enum ---
PlayerPosition stringToPosition(const string& pos) {
    if (pos == "QB") return PlayerPosition::QB;
    if (pos == "RB") return PlayerPosition::RB;
    if (pos == "WR") return PlayerPosition::WR;
    if (pos == "TE") return PlayerPosition::TE;
    if (pos == "K") return PlayerPosition::K;
    return PlayerPosition::NUM_POSITIONS;
}

// --- Helper: Trim spaces ---
string trim(const string& s) {
    string result = s;
    result.erase(result.begin(), find_if(result.begin(), result.end(), [](unsigned char ch) { return !isspace(ch); }));
    result.erase(find_if(result.rbegin(), result.rend(), [](unsigned char ch) { return !isspace(ch); }).base(), result.end());
    return result;
}

// ======================================================
// loadTeam()
// ======================================================
void loadTeam(Team* team, ifstream& fin) {
    team->roster.clear();
    string line;
    while (getline(fin, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string name, posStr;
        int jersey, rating;
        getline(ss, name, ',');
        getline(ss, posStr, ',');
        ss >> jersey;
        ss.ignore(1, ',');
        ss >> rating;
        Player p;
        p.name = trim(name);
        p.position = stringToPosition(trim(posStr));
        p.jerseyNumber = jersey;
        p.rating = rating;
        team->roster.push_back(p);
    }
}

// ======================================================
// chooseOpponent()
// ======================================================
string chooseOpponent(const string& teamName, vector<string>& teams, int seed) {
    vector<string> pool;
    for (auto& t : teams)
        if (t != teamName)
            pool.push_back(t);
    if (pool.empty()) return "UNAVAILABLE";
    mt19937 gen(seed);
    uniform_int_distribution<int> dist(0, pool.size() - 1);
    return pool[dist(gen)];
}

// ======================================================
// saveGameStats()
// ======================================================
void saveGameStats(const Team* home, const Team* away) {
    vector<const Team*> both = {home, away};

    for (auto* t : both) {
        for (auto& player : t->roster) {
            string filename = t->teamName + "_" + to_string(player.jerseyNumber) + ".csv";
            bool exists = ifstream(filename).good();
            ofstream fout(filename, ios::app);

            if (!exists) {
                fout << "Opponent,PassAtt,PassComp,RushAtt,TD,PassYds,RushYds\n";
            }

            fout << "@" << (t == home ? away->teamName : home->teamName)
                 << ",0,0,0,0,0,0\n";
            fout.close();
        }
    }
}

// ======================================================
// playGame()
// ======================================================
Error playGame(vector<string>& teams) {
    cout << "Do you want to play a game, modify the roster, or exit the program (game/roster/exit)?\n> game\n";
    cout << "Choose a team to start the game. Available teams: ";
    for (size_t i = 0; i < teams.size(); ++i) {
        cout << teams[i];
        if (i < teams.size() - 1) cout << ", ";
    }
    cout << ".\n> ";

    string chosen;
    getline(cin, chosen);
    chosen = trim(chosen);

    if (find(teams.begin(), teams.end(), chosen) == teams.end()) {
        cout << "The team provided is not available. Please try again.\n";
        return Error::UNAVAILABLE;
    }

    cout << "The " << chosen << " are successfully selected.\n";
    string opponent = chooseOpponent(chosen, teams, 1);
    cout << "You are playing against the " << opponent << ".\nPress Enter to continue...\n";

    Team home, away;
    home.teamName = chosen;
    away.teamName = opponent;

    string homeFile = chosen + ".csv";
    string awayFile = opponent + ".csv";
    ifstream fhome(homeFile), faway(awayFile);
    if (!fhome.good() || !faway.good()) {
        cout << "Missing team file.\n";
        return Error::UNAVAILABLE;
    }

    loadTeam(&home, fhome);
    loadTeam(&away, faway);
    fhome.close();
    faway.close();

    Scoreboard sb;
    runPossession(&home, &away, &sb);
    cout << "Player statistics are saved.\nGame over.\n";
    saveGameStats(&home, &away);
    return Error::SUCCESS;
}

// ======================================================
// help()
// ======================================================
void help() {
    cout << "\nEnter \"display\" followed by a team's name to print all players on the team.\n";
    cout << "Usage example: \"display Chiefs\"\n\n";
    cout << "Enter \"add\" followed by a team's name and the new player's name, position, jersey number, and rating using the comma symbol as a delimiter.\n";
    cout << "Usage example: \"add Chiefs John Doe, QB, 99, 81\"\n\n";
    cout << "Enter \"exit\" to stop interaction with rosters.\n\n";
}

// ======================================================
// displayPlayers()
// ======================================================
Error displayPlayers(const string& teamName) {
    string filename = teamName + ".csv";
    ifstream fin(filename);
    if (!fin.good()) {
        cout << "The team provided is not available. Please try again.\n";
        return Error::UNAVAILABLE;
    }

    cout << left << setw(25) << "Name" << setw(10) << "Position"
         << setw(10) << "Number" << setw(10) << "Rating\n";

    string line;
    while (getline(fin, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string name, pos;
        int num, rating;
        getline(ss, name, ',');
        getline(ss, pos, ',');
        ss >> num;
        ss.ignore(1, ',');
        ss >> rating;
        cout << left << setw(25) << trim(name)
             << setw(10) << trim(pos)
             << setw(10) << num
             << setw(10) << rating << "\n";
    }

    fin.close();
    return Error::SUCCESS;
}

// ======================================================
// addPlayer()
// ======================================================
Error addPlayer(const string& teamName, const string& playerName, const string& playerPosition,
                int jersey, int rating) {
    string filename = teamName + ".csv";
    ifstream fin(filename);
    if (!fin.good()) {
        cout << "The team provided is not available. Please try again.\n";
        return Error::UNAVAILABLE;
    }

    vector<Player> existing;
    string line;
    while (getline(fin, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string name, pos;
        int num, rate;
        getline(ss, name, ',');
        getline(ss, pos, ',');
        ss >> num;
        ss.ignore(1, ',');
        ss >> rate;
        Player p{trim(name), stringToPosition(trim(pos)), num, rate};
        existing.push_back(p);
    }
    fin.close();

    // Validate
    PlayerPosition posEnum = stringToPosition(playerPosition);
    if (posEnum == PlayerPosition::NUM_POSITIONS || jersey <= 0 || rating <= 0) {
        cout << "The player position, jersey number, or rating is invalid. Please try again.\n";
        return Error::INVALID;
    }

    for (auto& p : existing) {
        if (p.jerseyNumber == jersey) {
            cout << "The jersey number is not available. Please try again.\n";
            return Error::UNAVAILABLE;
        }
    }

    ofstream fout(filename, ios::app);
    fout << playerName << ", " << playerPosition << ", " << jersey << ", " << rating << "\n";
    fout.close();
    cout << playerName << " is added to the " << teamName << "' roster.\n";
    return Error::SUCCESS;
}

// ======================================================
// processRosterCommands()
// ======================================================
Error processRosterCommands() {
    string input;
    cout << "Choose from the following commands: help, display, add, exit\n";

    while (true) {
        cout << "> ";
        getline(cin, input);
        input = trim(input);
        if (input.empty()) continue;

        stringstream ss(input);
        string cmd;
        ss >> cmd;

        if (cmd == "help") {
            help();
        } else if (cmd == "display") {
            string team;
            ss >> team;
            if (team.empty()) {
                cout << "The team name is missing. Please enter a team name. Type \"help\" for help.\n";
                return Error::MISSING;
            }
            displayPlayers(team);
        } else if (cmd == "add") {
            string team;
            ss >> team;
            string rest;
            getline(ss, rest);
            rest = trim(rest);

            if (team.empty()) {
                cout << "The team name is missing. Please enter a team name. Type \"help\" for help.\n";
                return Error::MISSING;
            }
            if (rest.empty()) {
                cout << "The player name is missing. Please enter a player name. Type \"help\" for help.\n";
                return Error::MISSING;
            }

            string name, pos;
            int num, rate;
            stringstream info(rest);
            getline(info, name, ',');
            getline(info, pos, ',');
            info >> num;
            info.ignore(1, ',');
            info >> rate;
            addPlayer(team, trim(name), trim(pos), num, rate);
        } else if (cmd == "exit") {
            cout << "You successfully exited the modify roster menu.\n";
            return Error::SUCCESS;
        } else {
            cout << "The command provided is invalid. Please try again.\n";
        }
    }
}
