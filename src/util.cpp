#include "util.h"
#include <iostream>
#include <limits>
#include <ctime>
#include <fstream>
using namespace std;

/*
Inputs; int& size (size of array to be sorted, initial value unimportant)

Outputs; int* toSort (pointer to array to be sorted, either generated or imported), int size (doesn't return, but
since it is passed by reference the changes it makes to the size variable apply where this function is called)

Description; The initialize function first asks the user whether they want to generate a custom sized random list,
or if they would like to import an existing list of integers from a text file. 

If they decide to generate a custom list (selecting 1), it calls getSize() which prompts the user for the size to 
make the list, then instantiates an empty list of that size, then passes that list (and its size) to genData, to 
generate the random integers in the list. 

If they decide to import a list from a file, it prompts for the name of the file, opens it, checks if it exists,
if not it reprompts for the name until it finds a file that exists. If the file exists, it runs line by line to
check if each value is valid, while also incrementing a value to determine the size of the array (can be 
converted from string to integer). If it finds something invalid, it outputs an error and skips putting values 
into the array. If it is valid, it then runs line by line again this time adding each value into the array, then
returns it.
*/
int* initialize(int& size) {
    srand(time(0));
    string input = "";

    cout << "[1] Generate data\n[2] Import data (WARNING: File must be .txt and contain only integers separated by new lines or program will not work)\n\nEnter option ID (1/2); ";
    while (!(cin >> input) || (input != "1" && input != "2")) {
        cout << "Invalid input. Enter (1/2); ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    if (input == "1") {
        size = getSize();
        int* toSort = new int[size];
        genData(toSort, size);
        return toSort;
    } else {
        bool fileExists = false;
        while (!fileExists) {
            cout << "Enter .txt filename without extension (for a file <filename>.txt enter only <filename>); ";
            while (!(cin >> input)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            string fileName = input + ".txt";
            ifstream readFile(fileName);
            if (readFile) {
                fileExists = true;
                bool validFile = true;
                string text = "";
                while (getline(readFile, text)) {
                    try {
                        stoi(text);
                    } catch(invalid_argument) {
                        cout << "WARNING; " + fileName + " is an invalid format!" << endl;
                        validFile = false;
                    }
                    size++;
                }
                readFile.clear();
                readFile.seekg(0);
                int* toSort = new int[size];
                int i = 0;
                if (validFile) {
                    while (getline(readFile, text)) {
                        toSort[i] = stoi(text);
                        i++;
                    }
                }
                readFile.close();
                return toSort;
            } else {
                cout << "File " + fileName + " does not exist." << endl;
            }
            readFile.close();
        }
    }
}

/*
Inputs; none

Outputs; int size (size of array)

Description; This function simply prompts the user for an integer size for the list they wish to generate and sort,
gets the input (reprompting until it gets valid input), and returns the value.
*/
int getSize() {
    int size = 0;
    
    cout << "Enter integer size of list to generate and sort; ";
    while (!(cin >> size) || size <= 1) {
        cout << "Invalid input. Enter integer size; ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return size;
}

/*
Inputs; int toGen[] (array to be filled with random integers), int size (size of array to be filled)

Outputs; int toGen[] (this is not returned, but the modifications made by this function to the array apply where
it is called)

Description; This function simply takes in an array, and its size, and iterates over the array, changing each item
in it to a random value between 0-99999.
*/
void genData(int toGen[], int size) {
    for (int i = 0; i < size; i++) {
            toGen[i] = rand() % 100000;
    }
}

/*
Inputs; int toPrint[] (array to be printed), int size (size of array to be printed)

Outputs; prints all values in the specified array in order seperated by spaces

Description; This is a very simple function that takes the toPrint array, and uses its size to iterate over the
array and print each value seperated by spaces, only if the array is of length 250 or less (to prevent visual
clutter).
*/
void printArray(int toPrint[], int size) {
    if (toPrint && size && size < 251) {
        for (int i = 0; i < size; i++) {
            cout << to_string(toPrint[i]) + " ";
        }
        cout << endl;
    }
}

/*
Inputs; int toCheck[] (array to check), int size (size of array to check)

Outputs; prints whether the array is sorted (least to greatest)

Description; This simple function takes the toCheck array and uses its size to iterate over the array. At each item,
it checks if the previous item has a greater value. If it does, it immediately prints "Unsorted" and ends the loop,
as only one item being greater than the next is enough to make a list unsorted (from least to greatest). If it
instead reaches the end of the array without the loop breaking, it prints "Sorted".
*/
void checkSorted(int toCheck[], int size) {
    if (toCheck && size) {
        for (int i = 1, j = 0; i < size; i++) {
            if (toCheck[j] > toCheck[i]) {
                cout << endl << "Unsorted" << endl;
                break;
            } else if (i == size - 1) {
                cout << endl << "Sorted" << endl;
            }
            j = i;
        }
    }
}

/*
Inputs; int toMax[] (array to find max value in), int size (size of array to find max value in)

Outputs; int max (largest value in toMax array)

Description; This simple function first sets max to 0, then takes the array toMax and uses its size to iterate over
the list. At each index, it checks if the value at said index is greater than the max variable (initialized to 0).
If it is, it sets the max variable to the value at that index, otherwise it continues to the next index.
*/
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

/*
Inputs; int toSort[] (array to be sorted), int size (size of array to be sorted), int decplc (which decimal place to
sort by (i.e. 1 sorts by the first decimal place, 10 by the second, 100 by the 3rd, 1000 by the 4th, etc))

Outputs; int toSort[] (not returned, but edits array of values to be in order (least to greatest) by selected tens
place)

Description; This is the counting sort function, the helper for the radix sort. First, it creates two empty arrays;
sorted[] and occCount[], then the first for loop iterates over the size of the toSort[] array, and at each value it
divides the toSort value over decplc (to move to select the correct decimal place) and takes that value modulo ten,
to extract that decimal place from the larger ones. Then, it increments the value in occCount at the index equal to
the previously determined value (in essence, it isolates the value at the selected decimal place, and increments the
value in occCount at the corresponding index, in effect storing the occurences of each number at that decimal place
in occCount, this means occCount can only have as many values as can be stored in 1 digit (0-9, making 10 values)).

The second for loop then iterates from 1-9 (all non-zero indices counted in occCount) in occCOunt, at each index it 
adds the value of the previous index in occCount to the current one (it starts at 1 but adds i-1 so it really does 
this for every value in occCount that it can). This transforms occCount to have each index include the occurence of
the corresponding value, but also the occurences of all previous values, with index 9 having a total summary of all
occurences of all digits in that decimal place.

The third for loop then iterates backwards over the size of the toSort[] array, at each index it grabs the value from
toSort, and does a similar operation, dividing it by decplc and taking the modulo 10, but this time it subtracts 1, and
uses the resulting value to select an index in the sorted[] array, which it then sets equal to the value in toSort[]
at the current index. Then it again takes the value in toSort at the index, divides it by decplc, takes modulo 10, and
decrements the value in occCount at the index of the value from the previous calculation.

The 4rth for loop then iterates over toSort, setting the value at each index to the value at the corresponding index in
sorted[], finalizing toSort[] as sorted by the predetermined decimal place.
*/
void countSort(int toSort[], int size, int decplc) {
    int sorted[size], occCount[10] = {};

    for (int i = 0; i < size; i++) {
        occCount[(toSort[i] / decplc) % 10]++;
    }

    for (int i = 1; i < 10; i++) {
        occCount[i] += occCount[i - 1];
    }

    for (int i = size - 1; i >= 0; i--) {
        sorted[occCount[(toSort[i] / decplc) % 10] - 1] = toSort[i];
        occCount[(toSort[i] / decplc) % 10]--;
    }

    for (int i = 0; i < size; i++) {
        toSort[i] = sorted[i];
    }
}

/*
Inputs; int toSort[] (array to be sorted), int size (size of array to be sorted)

Outputs; int toSort[] (not returned, but changes made to array are applied where function is called)

Description; This is the radix sort function, which takes the array toSort and first gets the max value in the array.
Then, it starts a loop that iterates through the decimal places (starts with 1s place, next iteration is 10s, etc),
and calls the countSort function for each. Simply put, the largest value in the array is used to determine how many
decimal places to iterate over, then the counting sort is called once for each decimal place (sort by 1s, then by 10s,
then by 100s, etc.)
*/
void radixSort(int toSort[], int size) {
    int max = getMax(toSort, size);

    for (int decplc = 1; max/decplc > 0; decplc *= 10) {
        countSort(toSort, size, decplc);
    }
}

/*
Inputs; bool& done (boolean that determines whether the user is done running the program)

Outputs; bool& done (not returned, but passed by value so any changes to done are applied where function is called)

Description; This function simply prompts the user to determine whether or not they'd like to run it again, and
repeats the prompt/input until valid input is entered, then if the user selects y, it leaves done as false, if the
user selects n, it sets done to true.
*/
void checkRerun(bool& done) {
    string input = "";
    cout << endl << "Again? (y/n); ";
    while (!(cin >> input) || (input != "y" && input != "n")) {
        cout << "Invalid input. Enter (y/n); ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cout << endl;
    if (input == "n") {
        done = true;
    }
}