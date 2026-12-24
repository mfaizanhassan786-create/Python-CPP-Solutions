#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

int main() {
    srand(time(NULL));
    string player1, player2;
    int p1 = 0, p2 = 0, randValue;

    cout << "\nPlayer 1 please enter your name:\n";
    cin >> player1;
    cout << player1 << " roll dice five times:\n";
    for (int i = 0; i < 5; i++) {
        cout << i + 1 << " Time:";
        randValue = 1 + rand() % 6;
        system("pause");
        cout << randValue << endl;
        p1 = p1 + randValue;
    // }

    // cout << "\nPlayer 2 please enter your name:\n";
    // cin >> player2;
    // cout << player2 << " roll dice five times:\n";
    // for (int i = 0; i < 5; i++) {
    //     cout << i + 1 << " Time:";
    //     randValue = 1 + rand() % 6;
    //     system("pause");
    //     cout << randValue << endl;
    //     p2 = p2 + randValue;
    // }

    // if (p1 > p2)
    //     cout << player1 << " is Winner...";
    // else if (p1 == p2)
    //     cout << "\n Tie...";
    // else
    //     cout << endl << player2 << " is Winner...";

    return 0;
}