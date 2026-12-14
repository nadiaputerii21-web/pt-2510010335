#include <iostream>
#include <string>

using namespace std;

void cetakBiner(int n);
void cetakMundur(int n);
void cetakMaju(int n);
int jumlahLarik(const int a[], int jumlah);
int terbesarLarik(const int a[], int jumlah);
int hitungGenap(const int a[], int jumlah);
string balik(string s, int kiri, int kanan);
bool palindromKata(string s, int kiri, int kanan);

int main() {
    cout << "13 dalam biner : ";
    cetakBiner(13);
    cout << "\n";

    cout << "Hitung mundur  : ";
    cetakMundur(5);
    cout << "\n";

    cout << "Hitung maju    : ";
    cetakMaju(5);
    cout << "\n";

    int nilai[5] = {70, 85, 60, 95, 80};

    cout << "Jumlah larik   : " << jumlahLarik(nilai, 5) << "\n";
    cout << "Terbesar larik : " << terbesarLarik(nilai, 5) << "\n";
    cout << "Bilangan genap : " << hitungGenap(nilai, 5) << "\n";

    string kata = "terstruktur";
    cout << "Balik teks     : " << balik(kata, 0, kata.length() - 1) << "\n";

    string kata1 = "katak";
    string kata2 = "kasur";

    cout << "katak          : "
         << (palindromKata(kata1, 0, kata1.length() - 1) ? "Palindrom" : "Bukan Palindrom") << "\n";

    cout << "kasur          : "
         << (palindromKata(kata2, 0, kata2.length() - 1) ? "Palindrom" : "Bukan Palindrom") << "\n";

    return 0;
}

// Mencetak bilangan dalam bentuk biner
void cetakBiner(int n) {
    if (n < 2) {
        cout << n;
        return;
    }

    cetakBiner(n / 2);
    cout << n % 2;
}

// Mencetak angka dari n sampai 1
void cetakMundur(int n) {
    if (n == 0) {
        return;
    }

    cout << n << " ";
    cetakMundur(n - 1);
}

// Mencetak angka dari 1 sampai n
void cetakMaju(int n) {
    if (n == 0) {
        return;
    }

    cetakMaju(n - 1);
    cout << n << " ";
}

// Menjumlahkan seluruh elemen larik
int jumlahLarik(const int a[], int jumlah) {
    if (jumlah == 0) {
        return 0;
    }

    return a[jumlah - 1] + jumlahLarik(a, jumlah - 1);
}

// Mencari nilai terbesar dalam larik
int terbesarLarik(const int a[], int jumlah) {
    if (jumlah == 1) {
        return a[0];
    }

    int sisa = terbesarLarik(a, jumlah - 1);

    if (a[jumlah - 1] > sisa) {
        return a[jumlah - 1];
    }

    return sisa;
}

// Menghitung banyaknya bilangan genap dalam larik
int hitungGenap(const int a[], int jumlah) {
    if (jumlah == 0) {
        return 0;
    }

    int hitung = hitungGenap(a, jumlah - 1);

    if (a[jumlah - 1] % 2 == 0) {
        return hitung + 1;
    }

    return hitung;
}

// Membalik urutan teks
string balik(string s, int kiri, int kanan) {
    string hasil = "";

    if (kiri > kanan) {
        return hasil;
    }

    hasil += s[kanan];

    if (kiri < kanan) {
        hasil += balik(s, kiri + 1, kanan - 1);
        hasil += s[kiri];
    }

    return hasil;
}

// Memeriksa apakah kata merupakan palindrom
bool palindromKata(string s, int kiri, int kanan) {
    if (kiri >= kanan) {
        return true;
    }

    if (s[kiri] != s[kanan]) {
        return false;
    }

    return palindromKata(s, kiri + 1, kanan - 1);
}