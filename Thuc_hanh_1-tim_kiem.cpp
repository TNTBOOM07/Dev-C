#include <iostream>
#include <ctime>

using namespace std;

int linearSearch(int a[], int n, int x, int &soPhepSoSanh) {
    soPhepSoSanh = 0;
    for (int i = 0; i < n; i++) {
        soPhepSoSanh++;
        if (a[i] == x) {
            return i;
        }
    }
    return -1;
}

void bubbleSort(int a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (a[j] > a[j + 1]) {
                int temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
            }
        }
    }
}

int binarySearch(int a[], int n, int x, int &soPhepSoSanh) {
    soPhepSoSanh = 0;
    int left = 0, right = n - 1;

    while (left <= right) {
        int mid = (left + right) / 2;

        soPhepSoSanh++;
        if (a[mid] == x) {
            return mid;
        }

        soPhepSoSanh++;
        if (a[mid] < x) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1;
}

int main() {
    int n, x;
    int a[1000];

    cout << "Nhap so phan tu n: ";
    cin >> n;
    for (int i = 0; i < n; i++) {
        cout << "a[" << i << "] = ";
        cin >> a[i];
    }

    cout << "Nhap gia tri can tim x: ";
    cin >> x;

    int demLinear = 0, demBinary = 0;

    clock_t start1 = clock();
    int kq1 = linearSearch(a, n, x, demLinear);
    clock_t end1 = clock();
    double time1 = double(end1 - start1) / CLOCKS_PER_SEC;

    cout << "\n--- LINEAR SEARCH ---\n";
    cout << "Vi tri tim thay: " << kq1 << endl;
    cout << "So phep so sanh: " << demLinear << endl;
    cout << "Thoi gian chay: " << time1 << " giay\n";

    bubbleSort(a, n);

    clock_t start2 = clock();
    int kq2 = binarySearch(a, n, x, demBinary);
    clock_t end2 = clock();
    double time2 = double(end2 - start2) / CLOCKS_PER_SEC;

    cout << "\n--- BINARY SEARCH (Da sap xep mang) ---\n";
    cout << "Vi tri tim thay (sau sap xep): " << kq2 << endl;
    cout << "So phep so sanh: " << demBinary << endl;
    cout << "Thoi gian chay: " << time2 << " giay\n";

    return 0;
}