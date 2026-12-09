# Usulan Masalah: Sistem Manajemen Risiko Peminjaman Inventaris UKM

## 1. Konteks dan Calon Pengguna
* **Konteks:** Pengelolaan peminjaman barang operasional di salah satu Unit Kegiatan Mahasiswa (UKM) kampus (kamera DSLR, proyektor, speaker aktif, mikrofon nirkabel, dan tripod).
* **Calon Pengguna:** Pengurus divisi logistik UKM yang bertugas mencatat transaksi peminjaman dan memantau pengembalian alat.

## 2. Masalah dan Cara Penanganan Saat Ini
Peminjaman masih dicatat manual di buku log atau sistem yang kurang terintegrasi, seperti excel. Kalau kegiatan lagi padat, ada dua masalah:
1. Alat mahal yang telat susah dipantau karena catatannya tercampur semua.
2. Anggota yang masih menunggak atau sudah pegang banyak barang kadang tetap diizinkan pinjam.

## 3. Bukti Tahap Empathize
Saya mengamati langsung dan mewawancarai salah satu pengurus logistik. Penagihan sering terlewat karena tanggal kembali harus dicek satu per satu di buku log. Pengurus butuh alat sederhana yang bisa menandai peminjam bermasalah dan mengurutkan barang yang harus ditagih dulu.

## 4. Solusi, Manfaat, dan Rencana Teknis
Program berbasis terminal dalam bahasa C ini membantu pengurus logistik melalui fitur berikut:
* **Struktur Data & Validasi Blacklist:** Menyimpan hingga 20 transaksi menggunakan `struct Peminjaman` (8 atribut) dengan 5 data simulasi anonim (`Kim`, `Seo`, `Nam`, `Mo`, `Jong`), serta menolak peminjaman baru jika peminjam memiliki barang telat atau sudah memegang 2 barang aktif.
* **Klasifikasi Risiko & Rekap Aset:** Mengelompokkan transaksi ke status `AMAN`, `WASPADA`, atau `KRITIS` serta merekap total nilai aset di luar dan total nilai aset yang telat.
* **Sorting & Searching:** Menggunakan *Selection Sort* menurun (hari telat terbanyak, lalu nilai aset tertinggi) untuk menyusun prioritas penagihan, serta *Linear Search* untuk mencari data berdasarkan nama peminjam atau nama barang.

## 5. Batasan Program
Data hanya tersimpan selama program berjalan (maksimal 20). Program dijalankan di terminal, input tidak boleh pakai spasi (ganti dengan `_`), dan belum ada fitur pengembalian barang maupun denda.