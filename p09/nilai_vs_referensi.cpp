#include <iostream>

using namespace std;

// Prototipe fungsi
void tambahSatuSalinan(int x);
void tambahSatuAsli(int& x);
void tukar(int& a, int& b);
void bagiDua(int total, int& hasil, int& sisa);

int main() {
    int umur = 19;

    tambahSatuSalinan(umur);
    cout << "Setelah tambahSatuSalinan : " << umur << "\n";

    tambahSatuAsli(umur);
    cout << "Setelah tambahSatuAsli    : " << umur << "\n";

    int p = 3;
    int q = 8;
    tukar(p, q);
    cout << "Setelah tukar             : p = " << p << ", q = " << q << "\n";

    int hasil, sisa;
    bagiDua(17, hasil, sisa);
    cout << "Hasil bagi                : " << hasil << "\n";
    cout << "Sisa bagi                 : " << sisa << "\n";
    return 0;
}

void tambahSatuSalinan(int x) {
    x = x + 1;
    cout << "  di dalam salinan  : " << x << "\n";
}

void tambahSatuAsli(int& x) {
    x = x + 1;
    cout << "  di dalam referensi: " << x << "\n";
}

void tukar(int& a, int& b) {
    int sementara = a;
    a = b;
    b = sementara;
}

void bagiDua(int total, int& hasil, int& sisa) {
    hasil = total / 2;
    sisa = total % 2;
}