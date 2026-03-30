#include <iostream>
#include <fstream>
#include <map>
#include <cstdlib>
#include <ctime>
using namespace std;

string ComChoice() {
    string options[3] = {"rock", "paper", "scissors"};
    return options[rand() % 3];
}

int decideWin(const string &user, const string &comp) {
    if (user == comp) return 0;
    if ((user == "rock" && comp == "scissors") ||
        (user == "paper" && comp == "rock") ||
        (user == "scissors" && comp == "paper"))
        return 1;
    return -1;
}

map<string, int> loadScores(const string &filename) {
    map<string, int> scores;
    ifstream file(filename);
    string name;
    int score;
    while (file >> name >> score)
        scores[name] = score;
    return scores;
}

void saveScores(const map<string, int> &scores, const string &filename) {
    ofstream file(filename);
    for (const auto& entry : scores)
        file << entry.first << " " << entry.second << endl;
}

string PlayerChoice(int num) {
    if (num == 1) return "rock";
    if (num == 2) return "paper";
    if (num == 3) return "scissors";
    return "";
}

void showAllScores(const map<string, int>& scores) {
    cout << "---- Saved Scores ----" << endl;
    for (const auto& entry : scores) {
        cout << entry.first << ": " << entry.second << endl;
    }
    cout << "----------------------" << endl;
}

int main() {
    srand(time(0));
    const string dbFile = "winners.txt";

    while (true) {
        map<string, int> scores = loadScores(dbFile);
        string player;
        cout << "Enter your name: ";
        cin >> player;

        while (true) {
            cout << "Choose:\n1. rock\n2. paper\n3. scissors\nEnter 1, 2, or 3: ";
            int numChoice;
            cin >> numChoice;
            string choice = PlayerChoice(numChoice);

            if (choice == "") {
                cout << "Invalid choice. Please enter 1, 2, or 3.\n";
                continue;
            }

            string compChoice = ComChoice();
            cout << "You chose: " << choice << endl;
            cout << "Computer chose: " << compChoice << endl;

            int result = decideWin(choice, compChoice);
            if (result == 1) {
                cout << "You win!\n";
                scores[player]++;
                cout << "Score: " << scores[player] << endl;
                saveScores(scores, dbFile);
                cout << "Your score has been saved.\n";
            } else if (result == 0) {
                cout << "It's a tie! Continue playing.\n";
            } else {
                cout << "Computer wins! Game over.\n";
                cout << "Final score: " << scores[player] << endl;
                saveScores(scores, dbFile);
                cout << "Your score has been saved.\n";
                break;
            }
        }

        scores = loadScores(dbFile);
        cout << endl;
        showAllScores(scores);

        cout << "Do you want to play again? (y/n): ";
        char again;
        cin >> again;
        if (again != 'y' && again != 'Y') {
            cout << "Thanks for playing!\n";
            break;
        }
        cout << endl;
    }
    return 0;
}
