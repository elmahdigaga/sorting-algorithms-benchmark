#include <chrono>
#include <fstream>
#include <map>
#include <random>
#include <ctime>

#include "sorting-algorithms.hpp"

std::map<long long, double> bubble;
std::map<long long, double> selection;
std::map<long long, double> insertion;
std::map<long long, double> merge;
std::map<long long, double> quick;

void fillArray(int arr[], long long size);
void printArray(int arr[], long long size);
void fillFiles(long long minSize, long long maxSize);
void plot();

int main() {
    using std::chrono::duration;
    using std::chrono::duration_cast;
    using std::chrono::high_resolution_clock;
    using std::chrono::milliseconds;

    Sort sort;
    long long size = 0, minSize = 0, maxSize = 0;
    std::cout << "Enter the min size of the array:\n> ";
    std::cin >> minSize;
    std::cout << "Enter the max size of the array:\n> ";
    std::cin >> maxSize;

    for (size = minSize; size <= maxSize; ++size) {
        int arr[size];
        int tmp[size];
        duration<double, std::milli> time;
        fillArray(arr, size);
        sort.copy(arr, tmp, size);

        auto t1 = high_resolution_clock::now();
        sort.bubble(arr, size);
        auto t2 = high_resolution_clock::now();
        time = t2 - t1;
        bubble[size] = time.count();
        sort.copy(tmp, arr, size);

        t1 = high_resolution_clock::now();
        sort.selection(arr, size);
        t2 = high_resolution_clock::now();
        time = t2 - t1;
        selection[size] = time.count();
        sort.copy(tmp, arr, size);

        t1 = high_resolution_clock::now();
        sort.insertion(arr, size);
        t2 = high_resolution_clock::now();
        time = t2 - t1;
        insertion[size] = time.count();
        sort.copy(tmp, arr, size);

        t1 = high_resolution_clock::now();
        sort.mergeSort(arr, 0, size - 1);
        t2 = high_resolution_clock::now();
        time = t2 - t1;
        merge[size] = time.count();
        sort.copy(tmp, arr, size);

        t1 = high_resolution_clock::now();
        sort.quickSort(arr, 0, size - 1);
        t2 = high_resolution_clock::now();
        time = t2 - t1;
        quick[size] = time.count();
    }
    fillFiles(minSize, maxSize);
    plot();

    return 0;
}

void fillArray(int arr[], long long size) {
    std::default_random_engine generator(static_cast<unsigned>(time(0)));
    std::uniform_int_distribution<int> distribution(std::numeric_limits<int>::min(), std::numeric_limits<int>::max());

    for (long long i = 0; i < size; i++) {
        arr[i] = distribution(generator);
    }
}

void printArray(int arr[], long long size) {
    std::cout << std::endl;
    for (long long i = 0; i < size; i++) {
        std::cout << arr[i] << std::endl;
    }
}

void fillFiles(long long minSize, long long maxSize) {
    std::ofstream bubbleFile("bubbleFile.csv");
    std::ofstream selectionFile("selectionFile.csv");
    std::ofstream insertionFile("insertionFile.csv");
    std::ofstream mergeFile("mergeFile.csv");
    std::ofstream quickFile("quickFile.csv");

    for (long long i = minSize; i <= maxSize; ++i) {
        bubbleFile << i << ',' << bubble[i] << std::endl;
        selectionFile << i << ',' << selection[i] << std::endl;
        insertionFile << i << ',' << insertion[i] << std::endl;
        mergeFile << i << ',' << merge[i] << std::endl;
        quickFile << i << ',' << quick[i] << std::endl;
    }

    bubbleFile.close();
    selectionFile.close();
    insertionFile.close();
    mergeFile.close();
    quickFile.close();
}

void plot() {
    std::ofstream graphFile("Graph.gp");
    graphFile << "set datafile separator \",\"\nset grid\nplot \"bubbleFile.csv\" u 1:2 with lines title \"Bubble\", \\\n\"selectionFile.csv\" u 1:2 with lines title \"Selection\", \\\n\"insertionFile.csv\" u 1:2 with lines title \"Insertion\", \\\n\"mergeFile.csv\" u 1:2 with lines title \"Merge\", \\\n\"quickFile.csv\" u 1:2 with lines title \"Quick\"\npause -1";
    graphFile.close();
    system("gnuplot Graph.gp");
}
