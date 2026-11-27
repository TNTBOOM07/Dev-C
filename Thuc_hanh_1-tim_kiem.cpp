#include <iostream>
#include <cstdlib>
#include <ctime>
#include <chrono>

using namespace std;
using namespace std::chrono;

int a[100000];

void bubbleSort(int a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - i - 1; j++) {
            if (a[j] > a[j + 1]) {
                int temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

int linearSearch(int a[], int n, int x, int &soPhepSoSanh) {
    soPhepSoSanh = 0;
    for (int i = 0; i < n; i++) {
        soPhepSoSanh++;
        if (a[i] == x) return i;
    }
    return -1;
}

int binarySearch(int a[], int n, int x, int &soPhepSoSanh) {
    soPhepSoSanh = 0;
    int left = 0, right = n - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        soPhepSoSanh++;
        if (a[mid] == x) return mid;

        soPhepSoSanh++;
        if (a[mid] < x) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

int main() {
    int n;
    cout << "Nhap so luong phan tu n (toi da 100000): ";
    cin >> n;

    srand(time(0));
    for (int i = 0; i < n; i++) {
        a[i] = rand() % 100000;
    }

    int x;
    cout << "Nhap gia tri x can tim: ";
    cin >> x;

    int demLinear = 0, demBinary = 0;

    auto start1 = high_resolution_clock::now();
    int kq1 = linearSearch(a, n, x, demLinear);
    auto end1 = high_resolution_clock::now();
    auto time1 = duration_cast<microseconds>(end1 - start1).count();

    cout << "\n=== 1. LINEAR SEARCH ===" << endl;
    cout << "Vi tri tim thay: " << kq1 << endl;
    cout << "So phep so sanh: " << demLinear << endl;
    cout << "Thoi gian chay: " << time1 << " micro-giay" << endl;

    bubbleSort(a, n);

    auto start2 = high_resolution_clock::now();
    int kq2 = binarySearch(a, n, x, demBinary);
    auto end2 = high_resolution_clock::now();
    auto time2 = duration_cast<microseconds>(end2 - start2).count();

    cout << "\n=== 2. BINARY SEARCH (Sau khi sap xep) ===" << endl;
    cout << "Vi tri tim thay: " << kq2 << endl;
    cout << "So phep so sanh: " << demBinary << endl;
    cout << "Thoi gian chay: " << time2 << " micro-giay" << endl;

    return 0;
}