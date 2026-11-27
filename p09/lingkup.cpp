// Lingkup (scope) dan umur variabel: variabel lokal lahir saat fungsinya dipanggil dan mati saat fungsinya selesai.
// Variabel global hidup sepanjang program dan bisa diubah dari mana saja; itulah yang membuatnya sulit dilacak.
#include <iostream>

using namespace std;

int kuadrat(int n);
void catat(int& banyak);
void cetakDuaKali(int& banyak);

int main() {
    int n = 5;
    cout << "kuadrat(" << n << ") = " << kuadrat(n) << "\n";
    cout << "n di main tetap " << n << "\n";

    int banyak = 0;
    catat(banyak);
    catat(banyak);
    cetakDuaKali(banyak);

    cout << "banyak = " << banyak << "\n";
    return 0;
}

int kuadrat(int n) {
    n = n * n;
    return n;
}

void catat(int& banyak) {
    int hitung = 0;
    hitung++;
    banyak++;
    cout << "catat: hitung = " << hitung << ", banyak = " << banyak << "\n";
}

void cetakDuaKali(int& banyak) {
    banyak += 2;
    cout << "cetakDuaKali dipanggil\n";
}