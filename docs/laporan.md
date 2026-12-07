# Laporan Akhir Proyek: Sistem Manajemen Risiko Peminjaman Inventaris UKM

* **Nama:** Diaz Dwi Pamungkas
* **Program Studi:** Mekatronika dan Kecerdasan Buatan
* **Kelas:** 1A

---

## 1. Analisis Masalah dan Bukti Tahap Empathize
* **Konteks dan Pengguna:** Unit Kegiatan Mahasiswa (UKM) di lingkungan kampus mengelola berbagai peralatan operasional seperti kamera DSLR, proyektor, mikrofon nirkabel, speaker aktif, dan tripod. Pengguna utama sistem ini adalah pengurus divisi logistik/inventaris UKM.
* **Masalah dan Cara Penanganan Saat Ini:** Pencatatan transaksi peminjaman masih dilakukan secara manual menggunakan buku log tulis dan teknologi terbatas yang kurang terintegrasi. Pengurus logistik kesulitan memantau barang bernilai tinggi yang sudah melewati batas pengembalian dan tidak memiliki mekanisme penyaringan cepat untuk menahan peminjam yang masih menunggak agar tidak meminjam barang lain.
* **Bukti Tahap Empathize:** Berdasarkan observasi langsung dan wawancara singkat dengan salah satu pengurus divisi logistik UKM kampus, diperoleh temuan bahwa peminjaman alat sering menumpuk saat agenda kegiatan padat. Pengurus kesulitan memilah barang mana yang harus ditagih lebih dulu karena semua catatan tercampur hanya berdasarkan waktu pinjam.

## 2. Solusi, Kriteria Risiko, dan Batasan Program
Program berbasis terminal dalam bahasa C ini membantu pengurus logistik mengelola transaksi peminjaman aktif dengan aturan evaluasi berikut:
* **Klasifikasi Status Risiko:**
  * `KRITIS`: Keterlambatan lebih dari 3 hari (`telat > 3`), atau terlambat minimal 1 hari (`telat > 0`) dengan nilai aset barang minimal **Rp5.000.000** (`nilaiAset >= 5000000`).
  * `WASPADA`: Keterlambatan 1 sampai 3 hari (`1 <= telat <= 3`) dengan nilai aset di bawah **Rp5.000.000**.
  * `AMAN`: Belum melewati batas waktu peminjaman (`telat == 0`).
* **Aturan Blacklist Otomatis:** Pengajuan peminjaman baru ditolak apabila nama peminjam tercatat memiliki minimal 1 barang yang sedang telat (`telat > 0`) atau sudah memegang 2 barang aktif secara bersamaan.
* **Batasan Program:** Penyimpanan bersifat sementara di memori array selama program berjalan (belum menggunakan berkas eksternal/database), kapasitas dibatasi maksimal 20 transaksi aktif, input teks menggunakan format tanpa spasi (tanda `_`), serta belum mencakup fitur pengembalian barang maupun perhitungan denda uang.

## 3. Rancangan Data dan Pembagian 9 Fungsi
Data transaksi disimpan menggunakan array of struct `struct Peminjaman daftarPinjam[20]` dengan 8 atribut (`namaPeminjam`, `namaBarang`, `kategori`, `nilaiAset`, `lamaPinjam`, `batasHari`, `telat`, `statusRisiko`). Saat program dijalankan, 5 data simulasi anonim (`Kim`, `Seo`, `Nam`, `Mo`, `Jong`) otomatis dimuat.

Program dibagi menjadi **9 fungsi** di luar `main`:
1. `hitungHariTelat()`: Menghitung selisih hari keterlambatan.
2. `tentukanStatusRisiko()`: Menetapkan nilai `telat` dan label status risiko transaksi.
3. `inisialisasiDataContoh()`: Mengisi 5 data simulasi awal ke dalam array.
4. `cekKelayakanPeminjam()`: Mengevaluasi syarat kuota dan tunggakan sebelum transaksi baru diterima.
5. `tambahPeminjaman()`: Memvalidasi kapasitas, kelayakan peminjam, tipe data, dan rentang nilai input baru.
6. `tampilkanSemuaData()`: Menampilkan seluruh daftar transaksi dalam format baris teks terstruktur dengan pemisah tanda pipa (`|`).
7. `laporanEvaluasiAset()`: Merekap total nilai seluruh aset di luar, **Total Nilai Aset Telat**, serta jumlah barang yang telat.
8. `urutkanPrioritasPenagihan()`: Mengurutkan daftar transaksi berdasarkan tingkat urgensi penagihan.
9. `cariDataPeminjaman()`: Mencari transaksi tertentu berdasarkan nama peminjam atau nama barang.

## 4. Alasan Pemilihan Algoritma Sorting dan Searching
* **Selection Sort (`urutkanPrioritasPenagihan`):** Dipilih karena ukuran data maksimal hanya 20 elemen (`MAX_DATA = 20`), sehingga kompleksitas waktu $O(n^2)$ tetap sangat cepat dieksekusi di terminal dan meminimalkan jumlah operasi pertukaran (*swap*) struktur data `struct Peminjaman`. Pengurutan dilakukan secara menurun (*descending*) dengan dua kriteria: hari telat terbanyak sebagai prioritas utama, diikuti nilai aset tertinggi jika jumlah hari telatnya sama.
* **Linear Search (`cariDataPeminjaman`):** Dipilih karena pengguna dapat mencari data berdasarkan dua atribut yang berbeda (`namaPeminjam` atau `namaBarang`) tanpa harus mengurutkan ulang data terlebih dahulu berdasarkan salah satu kunci pencarian.

## 5. Keterbatasan dan Rencana Pengembangan
Keterbatasan utama program ini adalah data akan terhapus setelah program ditutup karena belum menggunakan penyimpanan berkas permanen (`FILE *`), serta pencocokan pencarian masih bersifat persis (*case-sensitive*). Pada pengembangan berikutnya, program dapat ditingkatkan dengan fitur simpan/muat berkas teks (`.txt`/`.csv`) dan pencatatan status pengembalian barang.