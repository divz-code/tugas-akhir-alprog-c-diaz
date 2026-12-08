# Pernyataan Penggunaan AI dan Sumber Belajar

## 1. Pernyataan Resmi
Saya menggunakan AI (Gemini dan Claude) dalam tugas ini. Bantuan yang saya peroleh adalah penjelasan `strcpy` dan `strcmp`, cara membersihkan *input buffer* agar `scanf` tidak *infinite loop*, kerangka dan pengecekan dokumentasi, serta saran penyuntingan bahasa dan contoh kalimat pengganti; bagian yang terpengaruh adalah validasi input di `src/main.c`, `README.md`, dan berkas di folder `docs/`; kontribusi saya adalah mewawancarai pengurus UKM, menentukan aturan *blacklist* dan batas Rp5.000.000, menggambar 4 *flowchart*, menulis logika 9 fungsi, dan menguji program; dan cara saya memeriksa hasilnya adalah mengompilasi ulang dengan `gcc src/main.c -o main.exe`, mencoba skenario input di terminal, dan mencocokkan dokumen dengan kode.

---

## 2. Ringkasan Interaksi AI Paling Berpengaruh

### Interaksi 1: Menerapkan `strcpy` dan `strcmp` pada Array of Struct dan Sorting
* **Pertanyaan / Perintah (Prompt):** *"Bagaimana cara menyalin string ke atribut struct dan membandingkan string saat melakukan pencarian atau pertukaran (swap) data struct di bahasa C?"*
* **Ringkasan Keluaran AI:** Menurut AI, string di C tidak bisa disalin pakai `=` atau dibandingkan pakai `==`, jadi harus pakai `strcpy()` dan `strcmp()` dari `<string.h>`. Untuk menukar data di *Selection Sort*, cukup pakai variabel sementara bertipe `struct`.
* **Bagian yang Diterima / Diubah / Ditolak:** Saya memakai `strcpy()` untuk mengisi status risiko dan `strcmp()` untuk mengecek nama peminjam/barang, termasuk di bagian *blacklist*.
* **Cara Memeriksa Hasilnya:** Saya mengompilasi program dengan GCC dan menguji fitur tambah data, validasi *blacklist* pada data `Kim`, serta pengurutan prioritas penagihan di terminal.

### Interaksi 2: Mengatasi *Infinite Loop* `scanf` dan Pembatasan Panjang String
* **Pertanyaan / Perintah (Prompt):** *"Mengapa saat input angka pada scanf di bahasa C diisi huruf, program mengalami infinite loop di terminal, dan bagaimana cara mengamankannya?"*
* **Ringkasan Keluaran AI:** Menurut AI, `scanf` mengembalikan nilai `0` saat gagal membaca angka dan membiarkan karakter salah tertinggal di *input buffer* sehingga perlu diperiksa dengan `scanf(...) != 1` lalu dibersihkan memakai `while (getchar() != '\n');`, serta disarankan memberi batas panjang `%49s`/`%29s` pada string.
* **Bagian yang Diterima / Diubah / Ditolak:** Saya menerima teknik pengecekan `scanf(...) != 1` dan pembersihan *buffer* tersebut, lalu menerapkannya pada menu utama dan tiga input numerik di fungsi `tambahPeminjaman()`.
* **Cara Memeriksa Hasilnya:** Saya menjalankan ulang program dan memasukkan huruf `abc` serta angka negatif pada menu maupun formulir tambah data untuk memastikan program tidak terjebak *loop* dan meminta input ulang dengan benar.

### Interaksi 3: Mengecek Dokumentasi
* **Pertanyaan / Perintah (Prompt):** *"Bantu periksa apakah seluruh file dokumentasi di folder docs/ dan README.md sudah sesuai dengan ketentuan tugas dan isi kode src/main.c."*
* **Ringkasan Keluaran AI:** AI memberikan kerangka dokumentasi per berkas serta menunjukkan beberapa ketidaksinkronan antara dokumen dan kode, seperti penyebutan jumlah fungsi (8 fungsi vs 9 fungsi aktual), selisih penulisan ambang batas, dan penyesuaian label evaluasi aset.
* **Bagian yang Diterima / Diubah / Ditolak:** Saya menerima perbaikan teknis pada dokumen dan memperbarui seluruh berkas (`README.md`, `rancangan.md`, `laporan.md`, `pengujian.md`, dan `catatan-proses.md`) secara bertahap agar selaras dengan kode final. Saya juga memakai sebagian contoh kalimat dari AI di `README.md`, `laporan.md`, dan `penggunaan-ai.md`, sebagian saya ubah sendiri.
* **Cara Memeriksa Hasilnya:** Saya memeriksa ulang setiap nama fungsi dan pesan keluaran terminal pada tabel pengujian dengan hasil eksekusi program sebenarnya.

---

## 3. Sumber Belajar Lain yang Digunakan
* Modul perkuliahan dan catatan praktikum mata kuliah Algoritma dan Pemrograman C (materi fungsi, array, `struct`, *Selection Sort*, dan *Linear Search*).
* Dokumentasi pustaka standar bahasa C (`<stdio.h>` dan `<string.h>`).