#include <cctype>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

const int MAKS = 50;
const double BOBOT_KEHADIRAN = 0.10;
const double BOBOT_MINGGUAN = 0.45;
const double BOBOT_UTS = 0.25;
const double BOBOT_UAS = 0.20;

// Satu kotak per mahasiswa
struct Mahasiswa {
    string nama;
    string npm;
    double nilai_akhir;
    string huruf;
};

// Fungsi v0.7 dan v0.8
int bacaJumlah();
string bacaNama();
double bacaKomponen(string label);
void bacaData(string& nama, string& npm, double& kehadiran,
              double& mingguan, double& uts, double& uas);
double hitungNilaiAkhir(double kehadiran, double mingguan,
                        double uts, double uas);
string hurufMutu(double nilai_akhir);
void perbaruiPenghitung(char awal, int& a, int& b,
                        int& c, int& d, int& e);
void cetakSebaran(int a, int b, int c, int d, int e);

// Fungsi v1.0
Mahasiswa bacaMahasiswa();
void cetakBaris(Mahasiswa m);
double rerataKelas(const Mahasiswa daftar[], int jumlah);
int hitungLulus(const Mahasiswa daftar[], int jumlah);
int indeksTertinggi(const Mahasiswa daftar[], int mulai, int jumlah);
void tukarMahasiswa(Mahasiswa& a, Mahasiswa& b);
void urutkanMenurun(Mahasiswa daftar[], int jumlah);
void cetakPeringkat(const Mahasiswa daftar[], int jumlah);
void hitungSebaran(const Mahasiswa daftar[], int jumlah,
                   int& a, int& b, int& c, int& d, int& e);

int main() {
    cout << "=== SiNilai v1.0 ===\n";

    int jumlah_mahasiswa = bacaJumlah();

    cout << fixed << setprecision(2);

    Mahasiswa daftar[MAKS];

    for (int i = 0; i < jumlah_mahasiswa; i++) {
        cout << "\n--- Mahasiswa ke-" << i + 1
             << " dari " << jumlah_mahasiswa << " ---\n";

        daftar[i] = bacaMahasiswa();
        cetakBaris(daftar[i]);
    }

    urutkanMenurun(daftar, jumlah_mahasiswa);
    cetakPeringkat(daftar, jumlah_mahasiswa);

    int jumlah_lulus = hitungLulus(daftar, jumlah_mahasiswa);

    int jumlah_a = 0;
    int jumlah_b = 0;
    int jumlah_c = 0;
    int jumlah_d = 0;
    int jumlah_e = 0;

    hitungSebaran(daftar, jumlah_mahasiswa,
                  jumlah_a, jumlah_b, jumlah_c,
                  jumlah_d, jumlah_e);

    cout << "\n=== Laporan Kelas ===\n";
    cout << "Jumlah mahasiswa : " << jumlah_mahasiswa << "\n";
    cout << "Lulus            : " << jumlah_lulus << "\n";
    cout << "Belum lulus      : "
         << jumlah_mahasiswa - jumlah_lulus << "\n";
    cout << "Rata-rata kelas  : "
         << rerataKelas(daftar, jumlah_mahasiswa) << "\n";

    cout << "Tertinggi        : " << daftar[0].nama
         << " (" << daftar[0].nilai_akhir << ")\n";

    cetakSebaran(jumlah_a, jumlah_b, jumlah_c,
                 jumlah_d, jumlah_e);

    return 0;
}

// ---------- Fungsi v0.7 dan v0.8 ----------

// Membaca jumlah mahasiswa
int bacaJumlah() {
    int jumlah = 0;

    cout << "Jumlah mahasiswa (1 sampai " << MAKS << "): ";
    cin >> jumlah;

    while (cin.fail() || jumlah < 1 || jumlah > MAKS) {
        cin.clear();
        cin.ignore(1000, '\n');

        cout << "Harus bilangan bulat 1 sampai "
             << MAKS << ". Coba lagi: ";

        cin >> jumlah;
    }

    cin.ignore(1000, '\n');

    return jumlah;
}

// Membaca nama mahasiswa
string bacaNama() {
    string nama;
    bool sah = false;

    do {
        cout << "Nama      : ";
        getline(cin, nama);

        int panjang = nama.length();
        bool ada_huruf = false;
        bool ada_angka = false;

        for (int k = 0; k < panjang; k++) {
            if (nama[k] != ' ') {
                ada_huruf = true;
            }

            if (isdigit(nama[k])) {
                ada_angka = true;
            }
        }

        if (!ada_huruf) {
            cout << "Nama tidak boleh kosong.\n";
        } else if (ada_angka) {
            cout << "Nama tidak boleh mengandung angka.\n";
        } else {
            sah = true;
        }

    } while (!sah);

    int panjang = nama.length();
    bool awal_kata = true;

    for (int k = 0; k < panjang; k++) {
        if (nama[k] == ' ') {
            awal_kata = true;
        } else if (awal_kata) {
            nama[k] = toupper(nama[k]);
            awal_kata = false;
        } else {
            nama[k] = tolower(nama[k]);
        }
    }

    return nama;
}

// Membaca komponen nilai
double bacaKomponen(string label) {
    double nilai = 0;

    cout << label << ": ";
    cin >> nilai;

    while (cin.fail() || nilai < 0 || nilai > 100) {
        cin.clear();
        cin.ignore(1000, '\n');

        cout << "Harus angka 0 sampai 100. "
             << label << ": ";

        cin >> nilai;
    }

    return nilai;
}

// Membaca seluruh data mahasiswa
void bacaData(string& nama, string& npm,
              double& kehadiran, double& mingguan,
              double& uts, double& uas) {

    nama = bacaNama();

    cout << "NPM       : ";
    getline(cin, npm);

    kehadiran = bacaKomponen("Kehadiran ");
    mingguan = bacaKomponen("Mingguan  ");
    uts = bacaKomponen("UTS       ");
    uas = bacaKomponen("UAS       ");

    cin.ignore(1000, '\n');
}

// Menghitung nilai akhir
double hitungNilaiAkhir(double kehadiran, double mingguan,
                        double uts, double uas) {

    return kehadiran * BOBOT_KEHADIRAN
         + mingguan * BOBOT_MINGGUAN
         + uts * BOBOT_UTS
         + uas * BOBOT_UAS;
}

// Menentukan huruf mutu
string hurufMutu(double nilai_akhir) {
    if (nilai_akhir >= 80) {
        return "A";
    } else if (nilai_akhir >= 75) {
        return "B+";
    } else if (nilai_akhir >= 70) {
        return "B";
    } else if (nilai_akhir >= 65) {
        return "C+";
    } else if (nilai_akhir >= 60) {
        return "C";
    } else if (nilai_akhir >= 40) {
        return "D";
    }

    return "E";
}

// Memperbarui penghitung huruf mutu
void perbaruiPenghitung(char awal, int& a, int& b,
                        int& c, int& d, int& e) {

    switch (awal) {
        case 'A':
            a++;
            break;

        case 'B':
            b++;
            break;

        case 'C':
            c++;
            break;

        case 'D':
            d++;
            break;

        default:
            e++;
    }
}

// Menampilkan sebaran huruf mutu
void cetakSebaran(int a, int b, int c, int d, int e) {
    cout << "\nSebaran huruf mutu:\n";

    for (char huruf = 'A'; huruf <= 'E'; huruf++) {
        int banyak = 0;

        if (huruf == 'A') {
            banyak = a;
        } else if (huruf == 'B') {
            banyak = b;
        } else if (huruf == 'C') {
            banyak = c;
        } else if (huruf == 'D') {
            banyak = d;
        } else {
            banyak = e;
        }

        cout << huruf << " | ";

        for (int j = 1; j <= banyak; j++) {
            cout << "#";
        }

        cout << " " << banyak << "\n";
    }
}

// ---------- Fungsi v1.0 ----------

// TODO 1: Membaca satu mahasiswa
Mahasiswa bacaMahasiswa() {
    Mahasiswa m = {};

    double kehadiran = 0;
    double mingguan = 0;
    double uts = 0;
    double uas = 0;

    bacaData(m.nama, m.npm, kehadiran,
             mingguan, uts, uas);

    m.nilai_akhir = hitungNilaiAkhir(
        kehadiran, mingguan, uts, uas
    );

    m.huruf = hurufMutu(m.nilai_akhir);

    return m;
}

// Mencetak satu baris mahasiswa
void cetakBaris(Mahasiswa m) {
    cout << "  " << left << setw(20) << m.nama
         << right << setw(7) << m.nilai_akhir
         << "  " << left << setw(3) << m.huruf;

    if (m.nilai_akhir >= 60) {
        cout << "Lulus\n";
    } else {
        cout << "Belum lulus\n";
    }
}

// TODO 2: Menghitung rata-rata kelas
double rerataKelas(const Mahasiswa daftar[], int jumlah) {
    double total = 0;

    for (int i = 0; i < jumlah; i++) {
        total += daftar[i].nilai_akhir;
    }

    return total / jumlah;
}

// TODO 3: Menghitung jumlah mahasiswa lulus
int hitungLulus(const Mahasiswa daftar[], int jumlah) {
    int lulus = 0;

    for (int i = 0; i < jumlah; i++) {
        if (daftar[i].nilai_akhir >= 60) {
            lulus++;
        }
    }

    return lulus;
}

// TODO 4: Mencari indeks nilai tertinggi
int indeksTertinggi(const Mahasiswa daftar[],
                    int mulai, int jumlah) {

    int indeks = mulai;

    for (int i = mulai + 1; i < jumlah; i++) {
        if (daftar[i].nilai_akhir >
            daftar[indeks].nilai_akhir) {

            indeks = i;
        }
    }

    return indeks;
}

// Menukar seluruh data mahasiswa
void tukarMahasiswa(Mahasiswa& a, Mahasiswa& b) {
    Mahasiswa sementara = a;
    a = b;
    b = sementara;
}

// TODO 5: Mengurutkan nilai dari tertinggi
void urutkanMenurun(Mahasiswa daftar[], int jumlah) {
    for (int i = 0; i < jumlah - 1; i++) {
        int indeks = indeksTertinggi(daftar, i, jumlah);

        if (indeks != i) {
            tukarMahasiswa(daftar[i], daftar[indeks]);
        }
    }
}

// TODO 6: Mencetak peringkat mahasiswa
void cetakPeringkat(const Mahasiswa daftar[], int jumlah) {
    cout << "\n=== Peringkat Mahasiswa ===\n";

    for (int i = 0; i < jumlah; i++) {
        cout << i + 1 << ". "
             << daftar[i].nama
             << " | NPM: " << daftar[i].npm
             << " | Nilai: " << daftar[i].nilai_akhir
             << " | Huruf: " << daftar[i].huruf
             << " | ";

        if (daftar[i].nilai_akhir >= 60) {
            cout << "Lulus\n";
        } else {
            cout << "Belum lulus\n";
        }
    }
}

// TODO 7: Menghitung sebaran huruf mutu
void hitungSebaran(const Mahasiswa daftar[], int jumlah,
                   int& a, int& b, int& c, int& d, int& e) {

    a = 0;
    b = 0;
    c = 0;
    d = 0;
    e = 0;

    for (int i = 0; i < jumlah; i++) {
        perbaruiPenghitung(
            daftar[i].huruf[0], a, b, c, d, e
        );
    }
}
