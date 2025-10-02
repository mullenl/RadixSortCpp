#include "util.h"
#include <iostream>
#include <limits>
using namespace std;

void printArray(int toPrint[], int size) {
    if (toPrint && size) {
        for (int i = 0; i < size; i++) {
            if (i < size - 1) {
                cout << to_string(toPrint[i]) + " ";
            }
        }
        cout << endl << endl;
    }
}

void checkSorted(int toCheck[], int size) {
    if (toCheck && size) {
        for (int i = 0, j = 0; i < size; i++) {
            if (toCheck[j] > toCheck[i]) {
                cout << "Unsorted" << endl << endl;
                break;
            } else if (i == size - 1) {
                cout << "Sorted" << endl << endl;
            }
            j = i;
        }
    }
}

int getMax(int toMax[], int size) {
    int max = 0;
    if (toMax && size) {
        for (int i = 0; i < size; i++) {
            if (max < toMax[i]) {
                max = toMax[i];
            }
        }
        return max;
    }
    return -1;
}

int getSize() {
    bool validSize = false;
    int size = 0;
    
    cout << "Enter integer size of list to generate and sort; ";
    while (!(cin >> size) || size <= 1) {
        cout << "Invalid input. Enter integer size; ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return size;
}

void countSort(int toSort[], int size, int tens) {
    int sorted[size], occCount[10] = {};

    for (int i = 0; i < size; i++) {
        occCount[(toSort[i] / tens) % 10]++;
    }

    for (int i = 1; i < 10; i++) {
        occCount[i] += occCount[i - 1];
    }

    for (int i = size - 1; i >= 0; i--) {
        sorted[occCount[(toSort[i] / tens) % 10] - 1] = toSort[i];
        occCount[(toSort[i] / tens) % 10]--;
    }

    for ( int i = 0; i < size; i++) {
        toSort[i] = sorted[i];
    }
}

void radixSort(int toSort[], int size) {
    int max = getMax(toSort, size);

    for (int tens = 1; max/tens > 0; tens *= 10) {
        countSort(toSort, size, tens);
    }
}