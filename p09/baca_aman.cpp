// Pelunasan utang Pertemuan 7: empat salinan pembacaan aman menjadi SATU fungsi yang dipanggil empat kali.
// bacaKomponen menerima label sebagai parameter dan mengembalikan angka yang sudah sah.
#include <cctype>
#include <iostream>
#include <string>
using namespace std;

double bacaKomponen(string label);
string bacaNama();
int bacaBulat(string label, int batas_bawah, int batas_atas);

int main() {
    string nama;
    double kehadiran, mingguan, uts, uas;
    int jumlah;

    nama = bacaNama();

    kehadiran = bacaKomponen("Kehadiran");
    mingguan = bacaKomponen("Mingguan");
    uts = bacaKomponen("UTS");
    uas = bacaKomponen("UAS");

    jumlah = bacaBulat("Jumlah mahasiswa", 1, 200);

    cout << "\nTersimpan: " << nama << " "
         << kehadiran << " "
         << mingguan << " "
         << uts << " "
         << uas << "\n";

    cout << "Jumlah mahasiswa: " << jumlah << "\n";

    return 0;
}

double bacaKomponen(string label) {
    double nilai;
    cout << label << " : ";
    cin >> nilai;
    while (cin.fail() || nilai < 0 || nilai > 200) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Harus angka 0 sampai 200. "
             << label << " : ";
        cin >> nilai;
    }
    return nilai;
}

string bacaNama() {
    string nama;
    bool valid;
    do {
        valid = true;

        cout << "Nama      : ";
        getline(cin >> ws, nama);

        if (nama.empty()) {
            valid = false;
        }

        for (char c : nama) {
            if (isdigit(static_cast<unsigned char>(c))) {
                valid = false;
                break;
            }
        }

        if (!valid) {
            cout << "Nama tidak boleh kosong atau mengandung angka.\n";
        }

    } while (!valid);

    bool awalKata = true;
    for (char &c : nama) {
        if (isspace(static_cast<unsigned char>(c))) {
            awalKata = true;
        } else {
            if (awalKata) {
                c = toupper(static_cast<unsigned char>(c));
                awalKata = false;
            } else {
                c = tolower(static_cast<unsigned char>(c));
            }
        }
    }

    return nama;
}

int bacaBulat(string label, int batas_bawah, int batas_atas) {
    int nilai;
    cout << label << " : ";
    cin >> nilai;

    while (cin.fail() || nilai < batas_bawah || nilai > batas_atas) {
        cin.clear();
        cin.ignore(1000, '\n');

        cout << "Harus angka " << batas_bawah
             << " sampai " << batas_atas << ". "
             << label << " : ";
        cin >> nilai;
    }
    return nilai;
}