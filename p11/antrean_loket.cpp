#include <iostream>
#include <string>
#include <limits>
using namespace std;

const int MAKS_ANTREAN = 50;

// Prototipe fungsi
int bacaBulat(string label, int bawah, int atas);

void ambilNomor(int nomor[], string nama[], bool dilayani[], int& jumlah, int& berikutnya);
void panggilBerikutnya(const int nomor[], const string nama[], bool dilayani[], int jumlah);
void lihatAntrean(const int nomor[], const string nama[], const bool dilayani[], int jumlah);
void cetakRekap(const int nomor[], const bool dilayani[], int jumlah);

int hitungBelumDilayani(const bool dilayani[], int jumlah);

// Program utama
int main() {
    int nomor[MAKS_ANTREAN] = {};
    string nama[MAKS_ANTREAN] = {};
    bool dilayani[MAKS_ANTREAN] = {};

    int jumlah = 0;
    int berikutnya = 1;
    int pilihan;
    do {
        cout << "\n=== SISTEM ANTREAN LOKET ===\n";
        cout << "1. Ambil nomor antrean\n";
        cout << "2. Panggil berikutnya\n";
        cout << "3. Lihat antrean\n";
        cout << "4. Rekap antrean\n";
        cout << "0. Selesai\n";
        pilihan = bacaBulat("Pilihan", 0, 4);

        switch (pilihan) {
            case 1:
                ambilNomor(nomor, nama, dilayani, jumlah, berikutnya);
                break;
            case 2:
                panggilBerikutnya(nomor, nama, dilayani, jumlah);
                break;
            case 3:
                lihatAntrean(nomor, nama, dilayani, jumlah);
                break;
            case 4:
                cetakRekap(nomor, dilayani, jumlah);
                break;
            default:
                cout << "Kasir ditutup. Terima kasih.\n";
        }
    } while (pilihan != 0);
    return 0;
}

// Fungsi validasi input bilangan bulat
int bacaBulat(string label, int bawah, int atas) {
    int nilai;
    while (true) {
        cout << label << ": ";
        cin >> nilai;
        if (cin.fail()) {
            cout << "Input harus berupa bilangan bulat.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        } else if (nilai < bawah || nilai > atas) {
            cout << "Masukkan angka " << bawah
                 << " sampai " << atas << ".\n";
        } else {
            return nilai;
        }
    }
}

// Fungsi mengambil nomor antrean
void ambilNomor(int nomor[], string nama[],
                bool dilayani[], int& jumlah, int& berikutnya) {

    if (jumlah >= MAKS_ANTREAN) {
        cout << "Antrean sudah penuh.\n";
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "\n=== Ambil Nomor Antrean ===\n";
    cout << "Masukkan nama: ";
    getline(cin, nama[jumlah]);

    while (nama[jumlah].empty()) {
        cout << "Nama tidak boleh kosong.\n";
        cout << "Masukkan nama: ";
        getline(cin, nama[jumlah]);
    }

    nomor[jumlah] = berikutnya;
    dilayani[jumlah] = false;

    cout << "Nomor antrean Anda: " << nomor[jumlah] << endl;
    cout << "Silakan menunggu panggilan.\n";

    jumlah++;
    berikutnya++;
}

// Fungsi memanggil antrean berikutnya
void panggilBerikutnya(const int nomor[], const string nama[],
                       bool dilayani[], int jumlah) {
    for (int i = 0; i < jumlah; i++) {
        if (!dilayani[i]) {
            dilayani[i] = true;
            cout << "\n=== Panggilan Antrean ===\n";
            cout << "Nomor antrean: " << nomor[i] << endl;
            cout << "Nama: " << nama[i] << endl;
            cout << "Silakan menuju loket.\n";
            return;
        }
    }
    cout << "Tidak ada antrean yang menunggu.\n";
}

// Fungsi melihat seluruh antrean
void lihatAntrean(const int nomor[], const string nama[],
                  const bool dilayani[], int jumlah) {
    cout << "\n=== DAFTAR ANTREAN ===\n";
    if (jumlah == 0) {
        cout << "Belum ada antrean.\n";
        return;
    }

    for (int i = 0; i < jumlah; i++) {
        cout << "Nomor: " << nomor[i]
             << " | Nama: " << nama[i]
             << " | Status: ";
        if (dilayani[i]) {
            cout << "Sudah dilayani";
        } else {
            cout << "Menunggu";
        }
        cout << endl;
    }
}

// Fungsi menghitung antrean yang belum dilayani
int hitungBelumDilayani(const bool dilayani[], int jumlah) {
    int belum = 0;
    for (int i = 0; i < jumlah; i++) {
        if (!dilayani[i]) {
            belum++;
        }
    }
    return belum;
}

// Fungsi menampilkan rekap antrean
void cetakRekap(const int nomor[], const bool dilayani[],
                int jumlah) {

    int menunggu = hitungBelumDilayani(dilayani, jumlah);
    int sudahDilayani = jumlah - menunggu;

    cout << "\n=== REKAP ANTREAN ===\n";
    cout << "Total antrean       : " << jumlah << endl;
    cout << "Sudah dilayani      : " << sudahDilayani << endl;
    cout << "Belum dilayani      : " << menunggu << endl;

    if (jumlah > 0) {
        cout << "Nomor terakhir      : " << nomor[jumlah - 1] << endl;
    }
}