#include <iostream>
#include <ctime>
#include <limits>
#include "util.h"
using namespace std;

int main() {
    bool done = false;
    while (!done) {
        const int sortSize = getSize();
        int toSort[sortSize] = {};
        srand(time(0));
        for (int i = 0; i < sortSize; i++) {
            toSort[i] = rand() % 1000;
        }
        if (sortSize < 1001) {
            printArray(toSort, sortSize);
            checkSorted(toSort, sortSize);
        }
        radixSort(toSort, sortSize);
        if (sortSize < 1001) {
            printArray(toSort, sortSize);
        }
        checkSorted(toSort, sortSize);
        string input = "";
        cout << endl << "Again? (y/n); ";
        while (!(cin >> input) || (input != "y" && input != "n")) {
            cout << "Invalid input. Enter (y/n); ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        if (input == "n") {
            done = true;
        }
    }
    return 0;
}