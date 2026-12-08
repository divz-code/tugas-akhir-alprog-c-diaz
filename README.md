# Sistem Manajemen Risiko Peminjaman Inventaris UKM

* **Nama:** Diaz Dwi Pamungkas
* **Program Studi:** Mekatronika dan Kecerdasan Buatan
* **Kelas:** 1A

---

## 1. Ringkasan Proyek
* **Masalah:** Pencatatan peminjaman inventaris UKM kampus (kamera, lensa, proyektor, dan perangkat audio) masih dilakukan secara manual di buku log. Pengurus logistik kesulitan memantau batas pengembalian alat bernilai tinggi dan sering kecolongan saat anggota yang masih menunggak tetap lolos meminjam barang lagi.
* **Calon Pengguna:** Pengurus divisi logistik/inventaris Unit Kegiatan Mahasiswa (UKM).
* **Solusi:** Program berbasis terminal dalam bahasa C untuk mencatat transaksi peminjaman baru dengan validasi *blacklist* otomatis, menghitung status risiko (`AMAN`, `WASPADA`, `KRITIS`), merekap total nilai aset yang telat, mengurutkan prioritas penagihan, serta mencari data peminjam atau barang.
* **Batasan:** Penyimpanan bersifat sementara di memori array (kapasitas 20 transaksi) selama program berjalan tanpa database/file permanen, menggunakan antarmuka teks di terminal (tanpa GUI), serta belum mencakup pencatatan pengembalian barang maupun perhitungan denda uang.

## 2. Daftar Fitur dan Pemetaan Konsep
Seluruh implementasi kode berada pada berkas [`src/main.c`](src/main.c) dengan total 9 fungsi di luar `main`:

| Konsep / Fitur | Lokasi Implementasi (`src/main.c`) | Keterangan |
| :--- | :--- | :--- |
| **Array of Struct** | `struct Peminjaman daftarPinjam[20]` | Menyimpan hingga 20 data transaksi dengan 8 atribut (`namaPeminjam`, `namaBarang`, `kategori`, `nilaiAset`, `lamaPinjam`, `batasHari`, `telat`, `statusRisiko`). |
| **Data Simulasi Awal** | `inisialisasiDataContoh()` | Mengisi 5 data contoh anonim (`Kim`, `Seo`, `Nam`, `Mo`, `Jong`) saat program dimulai. |
| **Hitung Keterlambatan** | `hitungHariTelat()` | Menghitung selisih hari keterlambatan (`lamaPinjam - batasHari`) atau mengembalikan `0` jika belum telat. |
| **Pengolahan Risiko** | `tentukanStatusRisiko()` | Menentukan status transaksi ke kategori `AMAN`, `WASPADA`, atau `KRITIS`. |
| **Validasi Blacklist** | `cekKelayakanPeminjam()` | Menolak peminjaman baru jika peminjam sudah memegang 2 barang aktif atau memiliki minimal 1 barang yang telat. |
| **Tambah Data** | `tambahPeminjaman()` | Mengecek sisa kapasitas, mengecek *blacklist*, membaca input dengan validasi tipe data dan pembersihan *buffer*, lalu menyimpan data baru. |
| **Tampilkan Data & Rekap** | `tampilkanSemuaData()`, `laporanEvaluasiAset()` | Menampilkan daftar peminjaman aktif serta merekap total nilai aset di luar, total nilai aset telat, dan jumlah barang telat. |
| **Sorting (Selection Sort)** | `urutkanPrioritasPenagihan()` | Mengurutkan data secara menurun berdasarkan hari telat terbanyak, lalu nilai aset tertinggi. |
| **Searching (Linear Search)** | `cariDataPeminjaman()` | Mencari transaksi berdasarkan kecocokan nama peminjam atau nama barang. |

## 3. Cara Kompilasi dan Menjalankan Program
* **Compiler & Lingkungan:** GCC (MinGW-w64) pada terminal Windows / VS Code.
* **Perintah Kompilasi:**
  ```bash
  gcc src/main.c -o main.exe
  ```
* **Perintah Menjalankan:**
  ```bash
  ./main.exe
  ```
* **Contoh Penggunaan:**
  1. Jalankan program dan pilih **Menu 2** untuk melihat 5 data peminjaman simulasi awal beserta status risikonya.
  2. Pilih **Menu 1** untuk menambah peminjaman baru (masukkan nama `Kim` untuk menguji penolakan *blacklist*, atau masukkan nama baru untuk menambah transaksi valid).
  3. Pilih **Menu 3** untuk melihat ringkasan total nilai aset di luar, total nilai aset telat, dan jumlah barang yang telat.
  4. Pilih **Menu 4** untuk mengurutkan prioritas penagihan, lalu cek hasilnya kembali di **Menu 2**.
  5. Pilih **Menu 5** untuk mencari data berdasarkan nama peminjam atau nama barang.

## 4. Dokumentasi Proyek
* [Usulan Masalah](docs/usulan-masalah.md)
* [Rancangan Program dan Flowchart](docs/rancangan.md)
* [Laporan Akhir](docs/laporan.md)
* [Dokumentasi Pengujian](docs/pengujian.md)
* [Catatan Proses Pengembangan](docs/catatan-proses.md)
* [Pernyataan Penggunaan AI dan Sumber Belajar](docs/penggunaan-ai.md)

## 5. Video Presentasi
* * Tautan Video Demo (Maks. 3 Menit): [Tonton Video Presentasi](https://www.instagram.com/reel/DgsQ9DaBGy4/?dmpr=ajdoaDR4c21tdWJv)

## 6. Keterbatasan dan Pustaka yang Digunakan
* **Keterbatasan:** Data transaksi akan hilang saat program ditutup karena belum menggunakan penyimpanan berkas eksternal (`FILE *`), serta kapasitas dibatasi maksimal 20 data aktif.
* **Pustaka Standar C:** Hanya menggunakan pustaka bawaan bahasa C (`<stdio.h>` dan `<string.h>`) tanpa pustaka pihak ketiga.