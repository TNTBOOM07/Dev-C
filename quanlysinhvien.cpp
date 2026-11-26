#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

struct SinhVien {
    string maSV;
    string hoTen;
    float diemCTDL;
    float diemKTLT;
    float diemTKW;
};

void khoiTaoSV(SinhVien &sv) {
    sv.maSV = "";
    sv.hoTen = "";
    sv.diemCTDL = 0.0;
    sv.diemKTLT = 0.0;
    sv.diemTKW = 0.0;
}

void nhapMotSV(SinhVien &sv) {
    cout << "Nhap ma sinh vien: ";
    getline(cin, sv.maSV);
    cout << "Nhap ho ten: ";
    getline(cin, sv.hoTen);
    cout << "Nhap diem CTDL: ";
    cin >> sv.diemCTDL;
    cout << "Nhap diem KTLT: ";
    cin >> sv.diemKTLT;
    cout << "Nhap diem TKW: ";
    cin >> sv.diemTKW;
    cin.ignore();
}

void nhapDanhSachSV(SinhVien ds[], int n) {
    cin.ignore();
    for (int i = 0; i < n; i++) {
        cout << "\n--- Nhap thong tin sinh vien thu " << i + 1 << " ---\n";
        khoiTaoSV(ds[i]);
        nhapMotSV(ds[i]);
    }
}

float tinhDiemTB(SinhVien sv) {
    return (sv.diemCTDL + sv.diemKTLT + sv.diemTKW) / 3.0;
}

void xuatDanhSachSV(SinhVien ds[], int n) {
    cout << "\n==================== DANH SACH SINH VIEN ====================\n";
    cout << left << setw(12) << "Ma SV"
         << setw(25) << "Ho Ten"
         << setw(10) << "CTDL"
         << setw(10) << "KTLT"
         << setw(10) << "TKW"
         << setw(10) << "Diem TB" << endl;
    cout << string(77, '-') << endl;

    for (int i = 0; i < n; i++) {
        cout << left << setw(12) << ds[i].maSV
             << setw(25) << ds[i].hoTen
             << setw(10) << fixed << setprecision(2) << ds[i].diemCTDL
             << setw(10) << ds[i].diemKTLT
             << setw(10) << ds[i].diemTKW
             << setw(10) << tinhDiemTB(ds[i]) << endl;
    }
}

void selectionSortTheoMaSV(SinhVien ds[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            if (ds[j].maSV < ds[minIdx].maSV) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            SinhVien temp = ds[i];
            ds[i] = ds[minIdx];
            ds[minIdx] = temp;
        }
    }
}

int binarySearchTheoMaSV(SinhVien ds[], int n, string maCanTim) {
    int left = 0;
    int right = n - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (ds[mid].maSV == maCanTim) {
            return mid;
        }
        if (ds[mid].maSV < maCanTim) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1;
}

int main() {
    int n;
    cout << "Nhap si so sinh vien: ";
    cin >> n;

    SinhVien ds[100];

    nhapDanhSachSV(ds, n);
    xuatDanhSachSV(ds, n);

    selectionSortTheoMaSV(ds, n);
    cout << "\nDanh sach sau khi sap xep tang dan theo Ma SV:";
    xuatDanhSachSV(ds, n);

    string maTim;
    cout << "\nNhap ma sinh vien can tim: ";
    getline(cin, maTim);

    int viTri = binarySearchTheoMaSV(ds, n, maTim);
    if (viTri != -1) {
        cout << "=> Tim thay sinh vien: " << ds[viTri].hoTen 
             << " | Diem TB: " << fixed << setprecision(2) << tinhDiemTB(ds[viTri]) << endl;
    } else {
        cout << "=> Khong tim thay sinh vien co ma: " << maTim << endl;
    }

    return 0;
}