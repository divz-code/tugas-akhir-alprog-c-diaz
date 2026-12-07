# Usulan Masalah: Sistem Manajemen Risiko Peminjaman Inventaris UKM

## 1. Masalah & Calon Pengguna
* **Konteks & Pengguna:** Pengurus divisi logistik/inventaris di Unit Kegiatan Mahasiswa (UKM) kampus yang mengelola peminjaman barang operasional bernilai lumayan mahal (kamera, lensa, proyektor, mic wireless, dan alat audio).
* **Masalah & Cara Saat Ini:** Pencatatan pinjam-meminjam masih pakai buku tulis atau catatan terpisah, Jikapun menggunakan teknologi, masih sangat sedikit tekonologi yang mengintegerasikan fungsi khusus peminjaman alat-alat ukm. Akibatnya, pengurus sering kecolongan saat ada alat mahal yang telat dikembalikan karena catatannya ketumpuk barang-barang kecil. Selain itu, anggota yang masih nunggak atau sudah pegang banyak barang sering kali tetap lolos saat mau pinjam alat lagi karena pengecekannya masih terasa lambat.

## 2. Bukti Tahap Empathize
Dari obrolan dan pengamatan bareng pengurus logistik UKM LIC LEPPIM 2026, kendala paling kerasa itu pas lagi sibuk acara kampus: mereka kesulitan ngecek cepat siapa saja yang pinjamannya sudah lewat batas hari dan alat mana yang harganya paling mahal buat ditagih duluan.

## 3. Solusi & Batasan
* **Solusi:** Program terminal berbasis bahasa C yang mencatat daftar peminjaman aktif, otomatis menolak anggota yang masuk *blacklist* (kalau lagi pegang ≥ 2 barang atau punya barang telat), menghitung tingkat risiko otomatis (`AMAN`, `WASPADA`, `KRITIS`), menampilkan rekap total nilai aset yang lagi dipinjam, mengurutkan prioritas penagihan, dan mencari data transaksi.
* **Batasan:** Data disimpan sementara di memori array (maksimal 20 data) selama program jalan tanpa database permanen, tidak pakai tampilan grafis (GUI), dan belum mencakup fitur penghapusan data pengembalian maupun hitung denda uang.

## 4. Rencana Data, Sorting, dan Searching
* **Struktur Data:** *Array of struct* `struct Peminjaman` berisi `namaPeminjam`, `namaBarang`, `kategori`, `nilaiAset`, `lamaPinjam`, `batasHari`, `telat`, dan `statusRisiko`.
* **Sorting (*Selection Sort*):** Mengurutkan daftar pinjaman berdasarkan jumlah hari telat paling banyak; kalau hari telatnya sama, diurutkan dari harga barang paling mahal supaya pengurus tahu mana yang harus ditagih duluan.
* **Searching (*Linear Search*):** Mencari catatan pinjaman berdasarkan nama peminjam atau nama barang tanpa harus mengurutkan data terlebih dahulu.