# Rancangan Top-Down: Sistem Antrean Loket
Rancangan ini menjelaskan perencanaan program Sistem Antrean Loket sebelum kode dibuat. Program digunakan untuk mengelola nomor antrean, memanggil pelanggan, melihat daftar antrean, dan menampilkan rekap pelayanan.

## 1. Masalah dan pengguna
Petugas loket melayani pelanggan berdasarkan urutan kedatangan. Setiap pelanggan mengambil nomor antrean dan menunggu sampai nomornya dipanggil. Petugas membutuhkan sistem sederhana untuk mencatat nama pelanggan, mengatur urutan panggilan, melihat status antrean, dan mengetahui jumlah pelanggan yang sudah maupun belum dilayani.

Pengguna: satu petugas loket, menggunakan satu komputer melalui terminal

## 2. Data yang disimpan (larik sejajar, indeks yang sama = satu pelanggan)

| Larik | Tipe | Isi | Berubah selama program? |
|---|---|---|---|
| `nomor[MAKS_ANTREAN]` | `int` | nomor antrean pelanggan | tidak |
| `nama[MAKS_ANTREAN]` | `string` | nama pelanggan | tidak |
| `dilayani[MAKS_ANTREAN]` | `bool` | status pelayanan pelanggan | ya, berubah menjadi true saat dipanggil |
| `jumlah` | `int` | jumlah pelanggan yang sudah mengambil nomor | ya, bertambah saat pelanggan mendaftar |
| `berikutnya` | `int` | nomor antrean berikutnya yang akan diberikan | ya, bertambah setiap nomor diambil |

Daya tampung antrean adalah 50 pelanggan.

## 3. Bagan hierarki

```
main
 |- bacaBulat
 |- ambilNomor
 |- panggilBerikutnya
 |- lihatAntrean
 |- cetakRekap
      |- hitungBelumDilayani
```

## 4. Tabel fungsi

| Fungsi | Tugas (satu kalimat) | Parameter | Mengembalikan | Tahap |
|---|---|---|---|---|
| `main` | Menampilkan menu utama berulang untuk mengelola antrean | - | 0 | 1 |
| `bacaBulat(label, bawah, atas)` | Membaca bilangan bulat dalam rentang yang ditentukan sampai input sah | label, batas bawah, batas atas | `int` yang sah | 2 |
| `ambilNomor(nomor, nama, dilayani, jumlah, berikutnya)` | Mencatat nama pelanggan dan memberikan nomor antrean baru | larik nomor, nama, status, jumlah dan nomor berikutnya | `void` | 3 |
| `panggilBerikutnya(nomor, nama, dilayani, jumlah)` | Memanggil pelanggan pertama yang belum dilayani dan mengubah statusnya | nomor dan nama hanya dibaca (`const`), status diubah | `void` | 3 |
| `lihatAntrean(nomor, nama, dilayani, jumlah)` | Menampilkan seluruh nomor, nama, dan status antrean pelanggan | tiga larik hanya dibaca (`const`) dan jumlah | `void` | 3 |
| `cetakRekap(nomor, dilayani, jumlah)` | Menampilkan total antrean, jumlah yang sudah dilayani, dan jumlah yang belum dilayani | nomor dan status hanya dibaca (`const`) serta jumlah | `void` | 3 |
| `hitungBelumDilayani(dilayani, jumlah)` | Menghitung jumlah pelanggan yang statusnya belum dilayani | larik status hanya dibaca (`const`) dan jumlah | `int` | 2 |


## 5. Uji yang direncanakan

- Ambil nomor antrean untuk Nadia dan Siti: nomor yang diberikan harus 1 dan 2
- Panggil antrean berikutnya: Nadia harus dipanggil lebih dahulu, kemudian Siti
- Lihat antrean: nama, nomor, dan status pelayanan harus ditampilkan dengan benar
- Rekap antrean: setelah Nadia dilayani dan Siti masih menunggu, total antrean 2, sudah dilayani 1, dan belum dilayani 1
- Ketik `abc` pada pilihan menu: input ditolak dan program meminta masukan kembali
- Ambil antrean sampai kapasitas 50 pelanggan: pendaftaran berikutnya harus ditolak karena antrean penuh