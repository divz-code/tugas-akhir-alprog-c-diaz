# Rancangan Program dan Progres Pengembangan

## 1. Alur Logika Program (Flowchart)

### 1.1 Flowchart Alur Utama
![Flowchart 1](1.jpg)

### 1.2 Flowchart Tambah Peminjaman & Cek Blacklist
![Flowchart 2](2.jpg)

### 1.3 Flowchart Perhitungan Status Risiko
![Flowchart 3](3.jpg)

### 1.4 Flowchart Sorting & Searching
![Flowchart 4](4.jpg)

## 2. Rancangan Struktur Data (`struct`)
Data peminjaman disimpan di dalam array `struct Peminjaman daftarPinjam[20]` (maksimal 20 transaksi dalam satu sesi). Isi atribut di dalamnya:

| Nama Atribut | Tipe Data | Fungsi |
| :--- | :--- | :--- |
| `namaPeminjam` | `char[50]` | Nama anggota UKM yang meminjam |
| `namaBarang` | `char[50]` | Nama alat yang dipinjam |
| `kategori` | `char[30]` | Jenis alat (misal: Elektronik, Audio, Optik) |
| `nilaiAset` | `double` | Perkiraan harga alat dalam Rupiah |
| `lamaPinjam` | `int` | Sudah berapa hari alat dipinjam |
| `batasHari` | `int` | Maksimal hari pinjam yang diperbolehkan |
| `telat` | `int` | Jumlah hari telat (`lamaPinjam - batasHari`, kalau belum telat nilainya `0`) |
| `statusRisiko` | `char[20]` | Label otomatis hasil hitung (`"AMAN"`, `"WASPADA"`, atau `"KRITIS"`) |

## 3. Daftar Fungsi Program
Supaya kode di `main()` tidak menumpuk, program dibagi jadi 8 fungsi terpisah:

1. `void inisialisasiDataContoh(...)` — Mengisi 5 data dummy awal (`Kim`, `Nam`, `Sam`, `Seo`, `Mo`) biar program langsung bisa dites pas baru dijalankan.
2. `void hitungStatusRisiko(...)` — Menghitung selisih hari telat sekaligus nentuin status risikonya masuk `AMAN`, `WASPADA`, atau `KRITIS`.
3. `int cekStatusBlacklist(...)` — Mengecek apakah orang yang mau pinjam lagi pegang 2 barang atau punya barang yang telat. Kalau iya, pengajuannya ditolak.
4. `void tambahPeminjaman(...)` — Mengecek sisa kapasitas array, memanggil cek *blacklist*, minta input data baru dari user, lalu menghitung status risikonya.
5. `void tampilkanSemuaData(...)` — Menampilkan semua daftar pinjaman aktif beserta status risikonya ke layar terminal.
6. `void tampilkanLaporanEvaluasi(...)` — Menghitung total harga semua barang yang lagi dipinjam, total harga barang yang statusnya `KRITIS`, sama jumlah barang yang telat.
7. `void urutkanPrioritas(...)` — Mengurutkan daftar pinjaman pakai *Selection Sort* dari yang telatnya paling lama dan harga barangnya paling mahal.
8. `void cariData(...)` — Mencari data pinjaman pakai *Linear Search* berdasarkan nama peminjam atau nama barang.

## 4. Kendala Saat Pengerjaan dan Perbaikannya
* **Kendala:** Saat tes input menu atau input angka (`scanf("%d", &pilihan)`), jika tidak sengaja terklik huruf, programnya langsung nge-bug jalan terus tanpa berhenti (*infinite loop*).
* **Perbaikan:** Ternyata karakter huruf yang salah ketik tadi masih nyangkut di *buffer* terminal dan dibaca ulang terus menerus oleh `scanf`. Akhirnya, saya menambahkan pengecekan `scanf(...) != 1` dan langsung membersihkan sisa karakter di *buffer* menggunakan `while (getchar() != '\n');` sebelum minta user input ulang. Setelah ditambahkan, input huruf aman dan langsung muncul peringatan input tidak valid.