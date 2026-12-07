# Pernyataan Penggunaan AI dan Sumber Belajar

Saya **menggunakan** AI dalam tugas ini sebagai asisten diskusi teknis. Bantuan yang saya peroleh adalah pemahaman sintaks manipulasi string (`strcpy` dan `strcmp`), solusi pembersihan *input buffer* `scanf`, dan kerangka format tabel dokumentasi; bagian yang terpengaruh adalah validasi input di `src/main.c` dan tata letak tabel laporan; kontribusi saya adalah merumuskan ide masalah inventaris UKM, menggambar 4 *flowchart*, menentukan aturan *blacklist* dan status risiko, membuat data contoh, serta menguji program; dan cara saya memeriksa hasilnya adalah dengan mengompilasi kode pakai GCC di VS Code lalu mengetes 7 kasus uji langsung di terminal.

## Interaksi AI Paling Berpengaruh

1. **Perbaikan Bug Input Buffer `scanf`**
   * **Prompt:** Menanyakan kenapa menu berulang terus (*infinite loop*) saat input angka diisi huruf pada fungsi `scanf`.
   * **Ringkasan Keluaran:** AI menyarankan pengecekan `scanf(...) != 1` dan mengosongkan sisa karakter di *buffer* dengan `while (getchar() != '\n');`.
   * **Diterima / Diubah / Ditolak:** Menerima solusi tersebut dan menerapkannya pada seluruh input angka di `src/main.c`.
   * **Cara Memeriksa:** Mengetes input huruf dan angka negatif di terminal untuk memastikan tidak ada lagi *infinite loop*.

2. **Fungsi String `strcpy` dan `strcmp` pada `struct`**
   * **Prompt:** Meminta contoh cara mengisi dan membandingkan string di dalam *array of struct* bahasa C.
   * **Ringkasan Keluaran:** AI menjelaskan penggunaan `<string.h>` yaitu `strcpy()` untuk mengisi teks dan `strcmp() == 0` untuk membandingkan teks.
   * **Diterima / Diubah / Ditolak:** Menerima penggunaan kedua fungsi tersebut dan menyesuaikan nama variabel dengan `struct Peminjaman`.
   * **Cara Memeriksa:** Menjalankan fitur **Tambah Peminjaman**, **Cek Blacklist**, dan **Cari Data** dengan data simulasi (`Kim`, `Nam`, `Sam`, `Seo`, `Mo`).

3. **Kerangka Dokumentasi Markdown**
   * **Prompt:** Meminta format struktur dokumen laporan dan tabel pengujian sesuai ketentuan repositori tugas.
   * **Ringkasan Keluaran:** AI memberikan templat bagian laporan dan kolom tabel kasus uji.
   * **Diterima / Diubah / Ditolak:** Menggunakan templat tabel tersebut lalu mengisi seluruh isinya berdasarkan 4 *flowchart* buatan sendiri dan hasil uji aktual di terminal.
   * **Cara Memeriksa:** Mengecek hasil tampilan Markdown di preview VS Code (`Ctrl + Shift + V`) dan halaman GitHub.