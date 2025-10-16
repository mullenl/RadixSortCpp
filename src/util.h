#ifndef UTIL_H
#define UTIL_H

int* initialize(int& size);
int getSize();
void genData(int toGen[], int size);
void printArray(int toPrint[], int size);
void checkSorted(int toCheck[], int size);
int getMax(int toMax[], int size);
void countSort(int toSort[], int size, int decplc);
void radixSort(int toSort[], int size);
void checkRerun(bool& done);

#endif