#ifndef SORT_H
#define SORT_H

#include <iostream>
#include <vector>

class Sort {
   private:
    using Index = long long;

    void swap(int& a, int& b) {
        int temp = a;
        a = b;
        b = temp;
    }

    void merge(int arr[], Index p, Index q, Index r) {
        Index n1 = q - p + 1;
        Index n2 = r - q;
        std::vector<int> L(n1), M(n2);

        for (Index i = 0; i < n1; ++i)
            L[i] = arr[p + i];
        for (Index j = 0; j < n2; ++j)
            M[j] = arr[q + 1 + j];

        Index i = 0;
        Index j = 0;
        Index k = p;

        while (i < n1 && j < n2) {
            if (L[i] <= M[j]) {
                arr[k] = L[i];
                ++i;
            } else {
                arr[k] = M[j];
                ++j;
            }
            k++;
        }

        while (i < n1) {
            arr[k] = L[i];
            ++i;
            k++;
        }
        while (j < n2) {
            arr[k] = M[j];
            ++j;
            k++;
        }
    }

    Index partition(int array[], Index low, Index high) {
        int pivot = array[high];
        Index i = (low - 1);

        for (Index j = low; j < high; j++) {
            if (array[j] <= pivot) {
                i++;
                swap(array[i], array[j]);
            }
        }

        swap(array[i + 1], array[high]);

        return (i + 1);
    }

   public:
    void display(int arr[], Index size) {
        for (Index i = 0; i < size; i++) {
            std::cout << arr[i] << std::endl;
        }
    }

    void copy(int a[], int b[], Index size) {
        for (Index i = 0; i < size; i++) {
            b[i] = a[i];
        }
    }

    void bubble(int arr[], Index size) {
        for (Index i = 0; i < size - 1; ++i) {
            for (Index j = 0; j < size - i - 1; ++j) {
                if (arr[j] > arr[j + 1]) {
                    swap(arr[j], arr[j + 1]);
                }
            }
        }
    }

    void selection(int arr[], Index size) {
        for (Index i = 0; i < size - 1; ++i) {
            Index min = i;
            for (Index j = i + 1; j < size; ++j) {
                if (arr[j] < arr[min])
                    min = j;
            }
            if (min != i) {
                swap(arr[i], arr[min]);
            }
        }
    }

    void insertion(int arr[], Index size) {
        for (Index i = 1; i < size; ++i) {
            int key = arr[i];
            Index j = i - 1;
            while (j >= 0 && arr[j] > key) {
                arr[j + 1] = arr[j];
                --j;
            }
            arr[j + 1] = key;
        }
    }

    void mergeSort(int arr[], Index l, Index r) {
        if (l < r) {
            Index m = l + (r - l) / 2;
            mergeSort(arr, l, m);
            mergeSort(arr, m + 1, r);
            merge(arr, l, m, r);
        }
    }

    void quickSort(int arr[], Index l, Index r) {
        if (l < r) {
            Index pi = partition(arr, l, r);
            quickSort(arr, l, pi - 1);
            quickSort(arr, pi + 1, r);
        }
    }
};

#endif