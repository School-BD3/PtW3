#include <iostream>
#include <vector>
#include <limits>
#include <random>

using namespace std;

int getMenuChoice() {
    int value;
    while (true) {
        cout << "Select option: ";
        cin >> value;
        if (cin.fail() || value < 0 || value > 3) {
            cout << "Invalid input. Enter number between 0 and 3.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
    }
}

int getPositiveInt(const string& prompt, int minVal = 1, int maxVal = 1000000) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail() || value < minVal || value > maxVal) {
            cout << "Invalid input. Enter integer between " << minVal << " and " << maxVal << ".\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
    }
}

int main() {

    random_device rd;
    mt19937 gen(rd());

    vector<int> digits = { 1,2,3,4,5 };

    while (true) {

        cout << "\n==== Probability Task 3 ====\n";
        cout << "1. Probability that two even digits appear in a row\n";
        cout << "2. Probability that second digit is even\n";
        cout << "3. Simulation mode\n";
        cout << "0. Exit\n";

        int choice = getMenuChoice();

        if (choice == 0) {
            cout << "Program exited.\n";
            break;
        }

        if (choice == 1) {

            double probability = (2.0 / 5.0) * (1.0 / 4.0);

            cout << "Probability: " << probability << "\n";
        }

        if (choice == 2) {

            double probability = 2.0 / 5.0;

            cout << "Probability: " << probability << "\n";
        }

        if (choice == 3) {

            cout << "\nSimulation modes:\n";
            cout << "1. Two even digits in a row\n";
            cout << "2. Second digit is even\n";
            cout << "0. Back\n";

            int simChoice = getMenuChoice();
            if (simChoice == 0) continue;

            int trials = getPositiveInt("Enter number of simulations: ", 1, 100000000);

            int success = 0;

            for (int i = 0; i < trials; i++) {

                vector<int> temp = digits;

                uniform_int_distribution<> dist1(0, temp.size() - 1);
                int firstIndex = dist1(gen);
                int first = temp[firstIndex];
                temp.erase(temp.begin() + firstIndex);

                uniform_int_distribution<> dist2(0, temp.size() - 1);
                int second = temp[dist2(gen)];

                if (simChoice == 1) {

                    if (first % 2 == 0 && second % 2 == 0) success++;
                }

                if (simChoice == 2) {

                    if (second % 2 == 0) success++;
                }
            }

            double probability = (double)success / trials;

            cout << "Successful events: " << success << "\n";
            cout << "Estimated probability: " << probability << "\n";
        }
    }

    return 0;
}