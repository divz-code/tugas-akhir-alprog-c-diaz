# Usulan Masalah Proyek: Sistem Manajemen Risiko Peminjaman Inventaris UKM

## 1. Konteks dan Calon Pengguna
* **Konteks:** Pengelolaan peminjaman barang operasional di lingkungan Unit Kegiatan Mahasiswa (UKM) kampus, seperti kamera DSLR, proyektor, speaker aktif, mikrofon nirkabel, dan tripod.
* **Calon Pengguna:** Pengurus divisi logistik/inventaris UKM yang bertanggung jawab mencatat keluar-masuk barang dan menagih pengembalian alat.

## 2. Masalah dan Cara Penanganan Saat Ini
Selama ini pencatatan peminjaman alat masih dilakukan secara manual di buku log tulis atau teknologi yang belum terintegrasi khusus untuk data peminjaman. Cara tersebut menimbulkan dua kendala utama saat kegiatan kampus sedang padat:
1. Pengurus kesulitan memantau alat bernilai tinggi yang sudah melewati batas pengembalian karena seluruh catatan tercampur tanpa penanda tingkat urgensi.
2. Pengurus sering kecolongan memberikan izin peminjaman baru kepada anggota yang sebenarnya masih menunggak pengembalian barang lain atau sudah memegang terlalu banyak alat.

## 3. Bukti Tahap Empathize
Berdasarkan pengamatan langsung dan wawancara singkat dengan salah satu pengurus divisi logistik UKM kampus LIC LEPPIM 2026, diketahui bahwa penagihan barang terlambat sering dilakukan karena pengurus harus memeriksa satu per satu tanggal kembali di buku log atau teknologi yang masih lambat. Dibutuhkan program terintegrasi yang mengatur skala prioritas, harga barang, dan keterlambatan guna memantau pengembalian barang yang lebih efisien.

## 4. Solusi dan Manfaat Program
Program berbasis terminal dalam bahasa C ini dirancang untuk membantu pengurus logistik melakukan empat hal utama:
* **Validasi Kelayakan Otomatis (*Blacklist*):** Menolak peminjaman baru jika peminjam masih memiliki minimal 1 barang yang telat atau sudah memegang 2 barang aktif.
* **Klasifikasi Status Risiko:** Mengelompokkan setiap transaksi ke status `AMAN`, `WASPADA`, atau `KRITIS` berdasarkan lama keterlambatan dan nilai aset barang.
* **Rekap Evaluasi Aset:** Menghitung total nilai seluruh aset yang sedang dipinjam di luar, total nilai aset yang telat dikembalikan, dan jumlah barang yang telat.
* **Prioritas Penagihan & Pencarian Cepat:** Mengurutkan transaksi dari keterlambatan terparah/nilai aset tertinggi serta mencari riwayat pinjaman aktif berdasarkan nama peminjam atau nama barang.

## 5. Batasan Program
Agar ruang lingkup proyek tetap realistis dan fokus pada penerapan algoritma dasar bahasa C, program ini memiliki batasan berikut:
* Penyimpanan data bersifat sementara di dalam memori array (kapasitas maksimal 20 transaksi) selama program berjalan, tanpa basis data atau penyimpanan berkas eksternal.
* Antarmuka berjalan penuh di terminal teks (tanpa tampilan grafis/GUI) dan input nama menggunakan format tanpa spasi (dipisah tanda `_`).
* Belum mencakup pencatatan proses pengembalian barang maupun perhitungan denda keterlambatan berupa uang.

## 6. Rencana Struktur Data, Sorting, dan Searching
* **Struktur Data:** Menggunakan `struct Peminjaman` dalam array berkapasitas 20 elemen dengan 8 atribut (`namaPeminjam`, `namaBarang`, `kategori`, `nilaiAset`, `lamaPinjam`, `batasHari`, `telat`, `statusRisiko`), dilengkapi 5 data contoh anonim (`Kim`, `Seo`, `Nam`, `Mo`, `Jong`).
* **Sorting:** Mengimplementasikan algoritma *Selection Sort* secara menurun (*descending*) berdasarkan kriteria utama jumlah hari telat terbanyak dan kriteria kedua nilai aset tertinggi.
* **Searching:** Mengimplementasikan algoritma *Linear Search* untuk mencari transaksi aktif berdasarkan kecocokan nama peminjam atau nama barang.