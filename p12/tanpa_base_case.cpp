#include <iostream>

using namespace std;

int hitungMundur(int n);
int faktorial(int n);

int main() {
    cout << "faktorial(5)  = " << faktorial(5) << endl;
    cout << "faktorial(-1) = " << faktorial(-1) << endl;

    cout << "Hitung mundur: ";
    cout << hitungMundur(3) << endl;

    cout << "Program selesai." << endl;

    return 0;
}

// Faktorial dengan base case untuk bilangan nol dan negatif
int faktorial(int n) {
    if (n <= 0) {
        return 1;
    }

    return n * faktorial(n - 1);
}

// Hitung mundur dengan base case
int hitungMundur(int n) {
    if (n <= 0) {
        return 0;
    }

    cout << n << " ";
    return hitungMundur(n - 1);
}