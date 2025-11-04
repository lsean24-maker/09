#ifndef CODE_H
#define CODE_H

#include <string>
#include <vector>
#include <fstream>
using namespace std;

// --- ENUMS AND STRUCTS FROM PREVIOUS ASSIGNMENT ---

enum class PlayerPosition { QB, RB, WR, TE, K, NUM_POSITIONS };

struct Player {
    string name = "missing";
    PlayerPosition position = PlayerPosition::NUM_POSITIONS;
    int jerseyNumber = 0;
    int rating = 0;
};

struct Team {
    string teamName = "missing";
    vector<Player> roster;
};

struct Scoreboard {
    int homeScore = 0;
    int awayScore = 0;
};

// --- NEW ENUM FOR ERRORS ---
enum class Error { SUCCESS, INVALID, MISSING, UNAVAILABLE, NUM_ERRORS };

// --- FUNCTION PROTOTYPES ---

// From Assignment 07 (still required for linking)
void runPossession(Team* home, Team* away, Scoreboard* board);

// New functions
void loadTeam(Team* team, ifstream& fin);
string chooseOpponent(const string& teamName, vector<string>& teams, int seed);
void saveGameStats(const Team* home, const Team* away);
Error playGame(vector<string>& teams);
void help();
Error displayPlayers(const string& teamName);
Error addPlayer(const string& teamName, const string& playerName, const string& playerPosition, int jersey, int rating);
Error processRosterCommands();

#endif
