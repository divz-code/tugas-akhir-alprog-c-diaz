# Rancangan Program dan Flowchart

## 1. Diagram Alir (Flowchart)

### 1.1 Alur Utama Program
![Flowchart Alur Utama](1.jpg)

### 1.2 Tambah Peminjaman dan Validasi Blacklist
![Flowchart Tambah Peminjaman](2.jpg)

*Catatan penyesuaian pada diagram 2.jpg: Pada implementasi kode `src/main.c`, nama fungsi penentu status ditulis sebagai `tentukanStatusRisiko()`.*

### 1.3 Laporan Evaluasi Aset
![Flowchart Laporan Evaluasi Aset](3.jpg)

*Catatan penyesuaian pada diagram 3.jpg: Pada implementasi kode `src/main.c`, variabel dan label akumulasi aset barang telat dinamai `totalNilaiTelat` ("Total Nilai Aset Telat") agar selaras dengan kondisi `lamaPinjam > batasHari`.*

### 1.4 Pengurutan Prioritas Penagihan (Selection Sort)
![Flowchart Selection Sort](4.jpg)

### 1.5 Alur Penentuan Status Risiko dan Pencarian (Linear Search)
* **Penentuan Status Risiko (`tentukanStatusRisiko`):** Fungsi menghitung selisih hari keterlambatan melalui `hitungHariTelat()`. Jika telat lebih dari 3 hari atau telat minimal 1 hari dengan nilai aset minimal Rp5.000.000, status ditetapkan sebagai `KRITIS`. Jika telat 1 sampai 3 hari dengan nilai aset di bawah Rp5.000.000, status ditetapkan sebagai `WASPADA`. Jika tidak telat (`0` hari), status ditetapkan sebagai `AMAN`.
* **Pencarian Data (`cariDataPeminjaman`):** Fungsi memeriksa apakah data kosong terlebih dahulu, lalu meminta kata kunci dari pengguna dan menelusuri elemen array dari indeks `0` hingga `jumlahData - 1` secara berurutan (*Linear Search*). Setiap elemen yang atribut `namaPeminjam` atau `namaBarang`-nya cocok persis dengan kata kunci langsung ditampilkan ke layar.

---

## 2. Rancangan Struktur Data (`struct Peminjaman`)

Program menggunakan `struct Peminjaman` yang disimpan dalam array statis berkapasitas `MAX_DATA = 20` (`struct Peminjaman daftarPinjam[20];`):

| Nama Atribut | Tipe Data | Ukuran / Keterangan |
| :--- | :--- | :--- |
| `namaPeminjam` | `char[]` | Panjang maksimal 50 karakter (tanpa spasi). |
| `namaBarang` | `char[]` | Panjang maksimal 50 karakter (spasi diganti `_`). |
| `kategori` | `char[]` | Panjang maksimal 30 karakter (`Elektronik`, `Multimedia`, `Audio`, `Aksesoris`). |
| `nilaiAset` | `double` | Estimasi harga/nilai barang dalam Rupiah (`> 0`). |
| `lamaPinjam` | `int` | Durasi peminjaman berjalan dalam hari (`>= 0`). |
| `batasHari` | `int` | Batas waktu maksimal peminjaman dalam hari (`> 0`). |
| `telat` | `int` | Selisih keterlambatan dalam hari (`0` jika belum melewati batas). |
| `statusRisiko` | `char[]` | Panjang maksimal 20 karakter (`AMAN`, `WASPADA`, atau `KRITIS`). |

---

## 3. Daftar dan Pembagian Tugas Fungsi (9 Fungsi di Luar `main`)

1. `hitungHariTelat(int lamaPinjam, int batasHari)` : Menghitung jumlah hari keterlambatan secara murni tanpa operasi input/output terminal.
2. `tentukanStatusRisiko(struct Peminjaman daftarPinjam[], int indeks)` : Mengisi atribut `telat` dan mengklasifikasikan `statusRisiko` (`AMAN`, `WASPADA`, atau `KRITIS`) pada indeks tertentu.
3. `inisialisasiDataContoh(struct Peminjaman daftarPinjam[], int *jumlahData)` : Mengisi 5 data simulasi awal (`Kim`, `Seo`, `Nam`, `Mo`, `Jong`) saat program dijalankan.
4. `cekKelayakanPeminjam(struct Peminjaman daftarPinjam[], int jumlahData, char namaPeminjam[])` : Memeriksa aturan *blacklist* (mengembalikan `1` jika peminjam memiliki tanggungan telat atau sudah meminjam minimal 2 barang aktif, dan `0` jika layak).
5. `tambahPeminjaman(struct Peminjaman daftarPinjam[], int *jumlahData)` : Memvalidasi kapasitas array, memeriksa kelayakan peminjam, membaca serta memvalidasi input transaksi baru, lalu menyimpannya ke array.
6. `tampilkanSemuaData(struct Peminjaman daftarPinjam[], int jumlahData)` : Menampilkan seluruh data transaksi aktif yang tersimpan di dalam array.
7. `laporanEvaluasiAset(struct Peminjaman daftarPinjam[], int jumlahData)` : Menghitung dan menampilkan rekap total nilai aset di luar, total nilai aset telat, dan jumlah barang yang telat.
8. `urutkanPrioritasPenagihan(struct Peminjaman daftarPinjam[], int jumlahData)` : Mengurutkan array menggunakan algoritma *Selection Sort* berdasarkan hari telat terbanyak dan nilai aset tertinggi.
9. `cariDataPeminjaman(struct Peminjaman daftarPinjam[], int jumlahData)` : Mencari data transaksi berdasarkan kecocokan persis nama peminjam atau nama barang menggunakan *Linear Search*.

---

## 4. Kendala Perancangan dan Upaya Perbaikan

* **Kendala:** Saat input angka pada menu utama atau formulir tambah peminjaman tidak sengaja diisi karakter huruf oleh pengguna, fungsi `scanf` gagal membaca angka dan meninggalkan karakter tersebut di *input buffer*, sehingga menyebabkan perulangan tak terbatas (*infinite loop*). Selain itu, pembacaan string dengan `%s` polos berisiko melebihi batas kapasitas array karakter.
* **Upaya Perbaikan:** Menambahkan pengecekan nilai kembalian `scanf(...) != 1` disertai pembersihan *buffer* menggunakan `while (getchar() != '\n');` pada setiap input angka, serta menerapkan pembatas lebar bacaan (`%49s` dan `%29s`) pada seluruh input string.