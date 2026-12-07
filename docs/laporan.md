# Laporan Akhir: Sistem Manajemen Risiko Peminjaman Inventaris UKM

## 1. Analisis Masalah dan Bukti Empathize
Di lingkungan Unit Kegiatan Mahasiswa (UKM), perputaran peminjaman barang operasional seperti kamera, lensa, proyektor, dan perangkat audio cukup tinggi, terutama menjelang kegiatan kampus. Selama ini pencatatan masih dilakukan secara manual di buku log, sehingga pengurus logistik kesulitan memantau batas waktu pengembalian, menyaring peminjam yang masih menunggak, serta menentukan barang mana yang harus ditagih lebih dulu.

Berdasarkan pengamatan dan obrolan bersama pengurus logistik UKM (**tahap empathize**), sering terjadi keterlambatan pengembalian alat bernilai mahal yang baru disadari ketika alat tersebut mendadak akan dipakai kegiatan berikutnya. Oleh karena itu, dibuat program berbasis terminal untuk mengklasifikasikan tingkat risiko peminjaman secara otomatis, memblokir peminjam bermasalah (*blacklist*), serta mengurutkan prioritas penagihan.

## 2. Solusi dan Batasan Program
* **Solusi:** Program berbasis terminal dalam bahasa C yang mampu mencatat peminjaman baru dengan validasi *blacklist* (maksimal 2 barang aktif dan 0 barang telat), menghitung status risiko otomatis (`AMAN`, `WASPADA`, `KRITIS`), menampilkan daftar peminjaman aktif, menyusun laporan evaluasi total nilai aset berisiko, mengurutkan prioritas penagihan, dan mencari data transaksi.
* **Batasan:** Data disimpan sementara di memori array (kapasitas maksimal 20 data) selama program berjalan tanpa penyimpanan database/file permanen, menggunakan antarmuka teks di terminal (tanpa GUI), serta belum mencakup pencatatan pengembalian barang maupun perhitungan denda keterlambatan.

## 3. Rancangan Data dan Pembagian Fungsi
Program menggunakan *array of struct* `struct Peminjaman daftarPinjam[20]` yang menyimpan 8 atribut: `namaPeminjam`, `namaBarang`, `kategori`, `nilaiAset`, `lamaPinjam`, `batasHari`, `telat`, dan `statusRisiko`.

Untuk menjaga kode tetap terstruktur, logika program dibagi menjadi 8 fungsi buatan sendiri di luar `main()`:
1. `inisialisasiDataContoh()`: Mengisi 5 data simulasi awal (`Kim`, `Nam`, `Sam`, `Seo`, `Mo`) agar fitur program dapat langsung diuji.
2. `hitungStatusRisiko()`: Menghitung selisih hari telat (`lamaPinjam - batasHari`) dan menentukan status risiko (`AMAN` jika tidak telat; `WASPADA` jika telat 1–3 hari atau nilai aset tinggi; `KRITIS` jika telat lebih dari 3 hari atau telat dengan nilai aset minimal Rp2.000.000).
3. `cekStatusBlacklist()`: Memeriksa apakah peminjam sudah memegang 2 barang aktif atau memiliki minimal 1 barang yang terlambat dikembalikan.
4. `tambahPeminjaman()`: Memvalidasi kapasitas array, memeriksa status *blacklist*, membaca input dengan pembersihan *buffer*, lalu langsung menghitung status risikonya.
5. `tampilkanSemuaData()`: Menampilkan seluruh daftar peminjaman aktif beserta status risikonya dalam bentuk tabel terformat di terminal.
6. `tampilkanLaporanEvaluasi()`: Menghitung total nilai rupiah seluruh aset yang sedang dipinjam, total nilai aset berstatus `KRITIS`, dan jumlah barang yang telat.
7. `urutkanPrioritas()`: Mengurutkan elemen *array of struct* berdasarkan urgensi penagihan.
8. `cariData()`: Menelusuri data untuk mencari kecocokan nama peminjam atau nama barang.

## 4. Pemilihan Algoritma Sorting dan Searching
* **Sorting — Selection Sort (`urutkanPrioritas`):** Dipilih karena jumlah maksimal data peminjaman aktif relatif kecil (20 elemen), sehingga proses pertukaran elemen sederhana dan ringan dijalankan tanpa memori tambahan. Pengurutan dilakukan secara menurun (*descending*) dengan kriteria utama **jumlah hari telat terbanyak**, dan jika sama dibandingkan berdasarkan **nilai aset tertinggi**.
* **Searching — Linear Search (`cariData`):** Dipilih karena urutan data di dalam array bisa berubah-ubah (misalnya setelah diurutkan berdasarkan prioritas risiko, bukan abjad nama). Dengan *Linear Search*, program memeriksa elemen satu per satu dari awal hingga akhir sehingga pencarian berdasarkan nama peminjam maupun nama barang tetap akurat dalam kondisi urutan data apa pun.