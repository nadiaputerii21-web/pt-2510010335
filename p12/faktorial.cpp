#include <iostream>
#include <string>

using namespace std;

int faktorial(int n);
int faktorialJejak(int n, int kedalaman);
int faktorialPerulangan(int n);

int main() {
    cout << "faktorial(5) = " << faktorial(5) << "\n";
    cout << "dengan perulangan: " << faktorialPerulangan(5) << "\n\n";

    cout << "Jejak pemanggilan faktorialJejak(4):\n";
    int hasil = faktorialJejak(4, 0);
    cout << "hasil akhir = " << hasil << "\n\n";

    for (int n = 12; n <= 13; n++) {
        cout << n << "! = " << faktorial(n) << "\n";
    }

    // Percobaan faktorial(0)
    cout << "\nfaktorial(0) = " << faktorial(0) << "\n";

    return 0;
}

int faktorial(int n) {
    if (n <= 1) {
        return 1;
    }
    return n * faktorial(n - 1);
}

int faktorialJejak(int n, int kedalaman) {
    string spasi(kedalaman * 2, ' ');

    cout << spasi << "masuk faktorial(" << n << ")\n";

    if (n <= 1) {
        cout << spasi << "base case, kembali 1\n";
        return 1;
    }

    int hasil = n * faktorialJejak(n - 1, kedalaman + 1);

    cout << spasi << "keluar faktorial(" << n << ") = " << hasil << "\n";

    return hasil;
}

int faktorialPerulangan(int n) {
    int hasil = 1;

    for (int i = 2; i <= n; i++) {
        hasil *= i;
    }

    return hasil;
}