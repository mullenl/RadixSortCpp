/*
Radix Sort with Counting Sort C++
Author; Lucas Mullen
Last edited; 10/16/25
Description; This is a simple program that prompts the user to determine whether they'd like to generate a custom sized array of integers to sort,
or if they want to import an existing array of integers from a file where each line is one integer. Whichever is chosen, the resultant unsorted
array is then passed through the radix sort function, which calls the counting sort function for each decimal place until the highest decimal place
of the largest value is sorted. It then prints the fact that it has been sorted, along with a readout of the array if it is small enough to not
clutter the screen. It then prompts whether the user would like to rerun the program.

\\\NOTE///: If you want to import data from a file, make sure the file is in the same directory as the compiled program.
*/
#include "util.h"
using namespace std;

int main() {
    bool done = false;

    while (!done) {
        int size = 0;
        int* toSort = initialize(size);
        checkSorted(toSort, size);
        printArray(toSort, size);
        radixSort(toSort, size);
        checkSorted(toSort, size);
        printArray(toSort, size);
        delete[] toSort;
        checkRerun(done);
    }
    return 0;
}