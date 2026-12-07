# Usulan Masalah: Sistem Manajemen Risiko Peminjaman Inventaris UKM

## 1. Konteks dan Calon Pengguna
* **Konteks:** Pengelolaan peminjaman barang operasional di salah satu Unit Kegiatan Mahasiswa (UKM) kampus (kamera DSLR, proyektor, speaker aktif, mikrofon nirkabel, dan tripod).
* **Calon Pengguna:** Pengurus divisi logistik/inventaris UKM yang bertugas mencatat transaksi peminjaman dan memantau pengembalian alat.

## 2. Masalah dan Cara Penanganan Saat Ini
Selama ini pencatatan peminjaman masih dilakukan secara manual di buku log tulis secara kronologis. Saat agenda kegiatan padat, pengurus mengalami dua kendala utama:
1. Kesulitan memantau alat bernilai tinggi yang sudah melewati batas waktu kembali karena seluruh catatan tercampur tanpa tanda tingkat urgensi.
2. Kecolongan memberikan izin pinjam baru kepada anggota yang masih menunggak pengembalian alat lain atau sudah memegang terlalu banyak barang.

## 3. Bukti Tahap Empathize
Berdasarkan pengamatan langsung dan wawancara singkat dengan salah satu pengurus logistik UKM kampus, penagihan barang terlambat sering terlewat karena pengurus harus memeriksa tanggal kembali satu per satu di buku log. Pengurus membutuhkan alat bantu sederhana untuk menyaring peminjam bermasalah secara otomatis dan mengurutkan barang yang paling mendesak untuk segera ditagih.

## 4. Solusi, Manfaat, dan Rencana Teknis
Program berbasis terminal dalam bahasa C ini membantu pengurus logistik melalui fitur berikut:
* **Struktur Data & Validasi Blacklist:** Menyimpan hingga 20 transaksi menggunakan `struct Peminjaman` (8 atribut) dengan 5 data simulasi anonim (`Kim`, `Seo`, `Nam`, `Mo`, `Jong`), serta menolak peminjaman baru jika peminjam memiliki barang telat atau sudah memegang 2 barang aktif.
* **Klasifikasi Risiko & Rekap Aset:** Mengelompokkan transaksi ke status `AMAN`, `WASPADA`, atau `KRITIS` serta merekap total nilai aset di luar dan total nilai aset yang telat.
* **Sorting & Searching:** Menggunakan *Selection Sort* menurun (hari telat terbanyak, lalu nilai aset tertinggi) untuk menyusun prioritas penagihan, serta *Linear Search* untuk mencari data berdasarkan nama peminjam atau nama barang.

## 5. Batasan Program
Penyimpanan bersifat sementara di memori array (maksimal 20 data) tanpa database/berkas eksternal, antarmuka berjalan di terminal teks (input tanpa spasi, menggunakan `_`), serta belum mencakup pencatatan pengembalian barang maupun perhitungan denda uang.