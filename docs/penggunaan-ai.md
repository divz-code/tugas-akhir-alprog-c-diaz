# Pernyataan Penggunaan AI dan Sumber Belajar

## 1. Pernyataan Resmi
Saya **menggunakan AI** (Gemini dan Claude) secara terbatas sebagai asisten belajar dan peninjau kode (*code reviewer*) dalam tugas ini; bantuan yang saya peroleh adalah penjelasan mengenai penggunaan fungsi `<string.h>` (`strcpy` dan `strcmp`) pada pertukaran elemen `struct`, penjelasan teknik pembersihan *input buffer* `getchar()` untuk mencegah *infinite loop* pada `scanf`, serta bimbingan penyusunan kerangka dan audit konsistensi dokumentasi Markdown; bagian yang terpengaruh adalah blok validasi input pada `src/main.c` dan kerapian struktur berkas di folder `docs/`;    kontribusi saya adalah merumuskan masalah dari wawancara pengurus UKM, menetapkan aturan *blacklist* dan ambang batas risiko Rp5.000.000, menggambar 4 diagram alir (*flowchart*), menulis logika 9 fungsi utama program, dan melakukan seluruh pengujian; dan cara saya memeriksa hasilnya adalah dengan mengompilasi ulang kode di terminal menggunakan perintah gcc src/main.c -o main.exe, menguji seluruh skenario input di terminal secara mandiri, dan memverifikasi kesesuaian kode dengan *flowchart*.

---

## 2. Ringkasan Interaksi AI Paling Berpengaruh

### Interaksi 1: Penerapan `strcpy` dan `strcmp` pada Array of Struct dan Sorting
* **Pertanyaan / Perintah (Prompt):** *"Bagaimana cara menyalin string ke atribut struct dan membandingkan string saat melakukan pencarian atau pertukaran (swap) data struct di bahasa C?"*
* **Ringkasan Keluaran AI:** AI menjelaskan bahwa tipe `char[]` di C tidak bisa disalin atau dibandingkan langsung memakai operator `=` atau `==`, melainkan harus menggunakan `strcpy()` dan `strcmp()` dari pustaka `<string.h>`, sedangkan pertukaran elemen dalam *Selection Sort* dapat langsung memakai variabel sementara bertipe `struct`.
* **Bagian yang Diterima / Diubah / Ditolak:** Saya menerima penggunaan `strcpy()` untuk pengisian status risiko dan `strcmp()` untuk pengecekan nama peminjam/barang, lalu menerapkannya sendiri pada aturan *blacklist* dan ambang batas Rp5.000.000 yang sudah saya rancang.
* **Cara Memeriksa Hasilnya:** Saya mengompilasi program dengan GCC dan menguji fitur tambah data, validasi *blacklist* pada data `Kim`, serta pengurutan prioritas penagihan di terminal.

### Interaksi 2: Mengatasi *Infinite Loop* `scanf` dan Pembatasan Panjang String
* **Pertanyaan / Perintah (Prompt):** *"Mengapa saat input angka pada scanf di bahasa C diisi huruf, program mengalami infinite loop di terminal, dan bagaimana cara mengamankannya?"*
* **Ringkasan Keluaran AI:** AI menjelaskan bahwa `scanf` mengembalikan nilai `0` saat gagal membaca angka dan membiarkan karakter salah tertinggal di *input buffer*, sehingga perlu diperiksa dengan `scanf(...) != 1` lalu dibersihkan memakai `while (getchar() != '\n');`, serta disarankan memberi batas panjang `%49s`/`%29s` pada string.
* **Bagian yang Diterima / Diubah / Ditolak:** Saya menerima teknik pengecekan `scanf(...) != 1` dan pembersihan *buffer* tersebut, lalu menerapkannya pada menu utama dan tiga input numerik di fungsi `tambahPeminjaman()`.
* **Cara Memeriksa Hasilnya:** Saya menjalankan ulang program dan memasukkan huruf `abc` serta angka negatif pada menu maupun formulir tambah data untuk memastikan program tidak terjebak *loop* dan meminta input ulang dengan benar.

### Interaksi 3: Bimbingan Kerangka dan Audit Konsistensi Dokumentasi
* **Pertanyaan / Perintah (Prompt):** *"Bantu periksa apakah seluruh file dokumentasi di folder docs/ dan README.md sudah sesuai dengan ketentuan tugas dan isi kode src/main.c."*
* **Ringkasan Keluaran AI:** AI memberikan kerangka dokumentasi per berkas serta menunjukkan beberapa ketidaksinkronan antara dokumen dan kode, seperti penyebutan jumlah fungsi (8 fungsi vs 9 fungsi aktual), selisih penulisan ambang batas, dan penyesuaian label evaluasi aset.
* **Bagian yang Diterima / Diubah / Ditolak:** Saya menerima perbaikan teknis pada dokumen dan memperbarui seluruh berkas (`README.md`, `rancangan.md`, `laporan.md`, `pengujian.md`, dan `catatan-proses.md`) secara bertahap agar selaras dengan kode final.
* **Cara Memeriksa Hasilnya:** Saya memeriksa ulang setiap nama fungsi dan pesan keluaran terminal pada tabel pengujian dengan hasil eksekusi program sebenarnya.

---

## 3. Sumber Belajar Lain yang Digunakan
* Modul perkuliahan dan catatan praktikum mata kuliah Algoritma dan Pemrograman C (materi fungsi, array, `struct`, *Selection Sort*, dan *Linear Search*).
* Dokumentasi pustaka standar bahasa C (`<stdio.h>` dan `<string.h>`).