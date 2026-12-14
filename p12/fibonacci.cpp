#include <iostream>

using namespace std;

int fib(int n, int& panggilan);
int fibPerulangan(int n);
int faktorialPanggilan(int n, int& panggilan);

int main() {
    // Menampilkan Fibonacci dari 0 sampai 10
    for (int n = 0; n <= 10; n++) {
        int panggilan = 0;
        cout << "fib(" << n << ") = " << fib(n, panggilan)
             << "  (" << panggilan << " panggilan)\n";
    }

    // Membandingkan Fibonacci rekursif dan perulangan
    int panggilan = 0;
    cout << "\nfib(30) = " << fib(30, panggilan)
         << "  (" << panggilan << " panggilan)\n";

    cout << "fibPerulangan(30) = " << fibPerulangan(30)
         << "  (29 putaran)\n";

    // Menghitung jumlah panggilan faktorial
    int panggilanFaktorial = 0;
    cout << "\nfaktorial(30) = "
         << faktorialPanggilan(30, panggilanFaktorial)
         << "  (" << panggilanFaktorial << " panggilan)\n";

    return 0;
}

// Fibonacci menggunakan rekursi
int fib(int n, int& panggilan) {
    panggilan++;

    if (n <= 1) {
        return n;
    }

    return fib(n - 1, panggilan) + fib(n - 2, panggilan);
}

// Fibonacci menggunakan perulangan
int fibPerulangan(int n) {
    int sebelum = 0;
    int sekarang = 1;

    for (int i = 2; i <= n; i++) {
        int berikut = sebelum + sekarang;
        sebelum = sekarang;
        sekarang = berikut;
    }

    if (n == 0) {
        return 0;
    }

    return sekarang;
}

// Faktorial dengan penghitung panggilan
int faktorialPanggilan(int n, int& panggilan) {
    panggilan++;

    if (n <= 1) {
        return 1;
    }

    return n * faktorialPanggilan(n - 1, panggilan);
}