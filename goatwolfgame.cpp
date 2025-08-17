#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

int main() {
    bool wolfLeft = true, goatLeft = true, cabbageLeft = true, playerLeft = true;
    bool gameOver = false;
    string input;
    int steps = 0;
    int maxSteps = 15; // Change this for different difficulty
    
    cout << "RIVER CROSSING (Max steps: " << maxSteps << ")\n";
    cout << "Rules:\n";
    cout << "1. Carry only one item at a time\n";
    cout << "2. Don't leave wolf & goat alone\n";
    cout << "3. Don't leave goat & cabbage alone\n\n";

    while (!gameOver) {
        // Display state
        cout << "Step " << steps << "/" << maxSteps << ": ";
        cout << "LEFT [";
        if (wolfLeft) cout << "W";
        if (goatLeft) cout << "G";
        if (cabbageLeft) cout << "C";
        cout << "] RIGHT [";
        if (!wolfLeft) cout << "W";
        if (!goatLeft) cout << "G";
        if (!cabbageLeft) cout << "C";
        cout << "]\n";

        // Check win
        if (!wolfLeft && !goatLeft && !cabbageLeft) {
            cout << "You won in " << steps << " steps!\n";
            break;
        }

        // Step limit
        if (steps >= maxSteps) {
            cout << "Step limit reached! Game over.\n";
            break;
        }

        // Get input
        cout << "Move (w/g/c/n): ";
        cin >> input;
        transform(input.begin(), input.end(), input.begin(), ::tolower);

        // Process move
        bool moved = false;
        if (input == "w" && playerLeft == wolfLeft) {
            wolfLeft = !wolfLeft;
            moved = true;
        } 
        else if (input == "g" && playerLeft == goatLeft) {
            goatLeft = !goatLeft;
            moved = true;
        } 
        else if (input == "c" && playerLeft == cabbageLeft) {
            cabbageLeft = !cabbageLeft;
            moved = true;
        }
        else if (input == "n") {
            moved = true;
        }

        if (moved) {
            steps++;
            playerLeft = !playerLeft;
            
            // Check lose conditions
            if ((wolfLeft && goatLeft && !playerLeft) || 
                (goatLeft && cabbageLeft && !playerLeft)) {
                cout << "You lost! ";
                if (wolfLeft && goatLeft) cout << "Wolf ate goat!\n";
                else cout << "Goat ate cabbage!\n";
                break;
            }
        }
    }
    return 0;
}
