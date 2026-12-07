# Pernyataan Penggunaan AI dan Sumber Belajar

## 1. Pernyataan Resmi
Saya **menggunakan AI** (Gemini dan Claude) secara terbatas sebagai asisten belajar dan peninjau kode (*code reviewer*) dalam tugas ini. Bantuan yang saya peroleh adalah diskusi penyusunan kriteria klasifikasi risiko, penjelasan konsep pembersihan *input buffer* pada bahasa C, serta audit konsistensi antara kode sumber, diagram alir, dan dokumentasi Markdown. Bagian yang terpengaruh adalah penambahan validasi input pada `src/main.c` dan penyelarasan format dokumentasi di folder `docs/`. 

Kontribusi saya adalah merumuskan studi kasus dari wawancara pengurus UKM, menggambar 4 diagram alir (*flowchart*), menulis logika utama program (`struct`, fungsi, *Selection Sort*, dan *Linear Search*), serta melakukan seluruh pengujian fungsional; dan cara saya memeriksa hasilnya adalah dengan mengompilasi ulang program menggunakan GCC, menguji setiap skenario kasus uji di terminal secara mandiri, serta memverifikasi kesesuaian setiap baris kode dengan *flowchart*.

---

## 2. Ringkasan Interaksi AI Paling Berpengaruh

### Interaksi 1: Diskusi Rancangan Aturan Risiko dan Struktur Data
* **Pertanyaan / Perintah (Prompt):** *"Bantu diskusikan kriteria status risiko (AMAN, WASPADA, KRITIS) dan aturan blacklist yang masuk akal untuk sistem peminjaman inventaris UKM dalam bahasa C menggunakan array of struct."*
* **Ringkasan Keluaran AI:** AI menyarankan penggunaan batas keterlambatan hari dan ambang nilai aset Rp5.000.000 untuk membedakan status `WASPADA` dan `KRITIS`, serta pembatasan maksimal 2 barang aktif per peminjam.
* **Bagian yang Diterima / Diubah / Ditolak:** Saya menerima konsep ambang batas hari dan nilai aset tersebut, mengubah nama atribut `struct` dan format data simulasi menjadi nama anonim (`Kim`, `Seo`, `Nam`, `Mo`, `Jong`), serta menolak saran penambahan fitur penyimpanan file eksternal (`FILE *`) dan fitur pengembalian barang agar program tetap sesuai batasan proyek.
* **Cara Memeriksa Hasilnya:** Saya menuangkan rancangan tersebut ke dalam 4 diagram alir (`1.jpg` hingga `4.jpg`) terlebih dahulu, lalu mengimplementasikannya sendiri ke dalam fungsi `tentukanStatusRisiko()` dan `cekKelayakanPeminjam()` dan mengujinya menggunakan 5 data contoh.

### Interaksi 2: Penanganan *Infinite Loop* dan Pembersihan *Input Buffer* di C
* **Pertanyaan / Perintah (Prompt):** *"Mengapa saat input angka pada scanf di bahasa C tidak sengaja diisi huruf, terminal mengalami infinite loop, dan bagaimana cara mengatasinya dengan pustaka standar stdio.h?"*
* **Ringkasan Keluaran AI:** AI menjelaskan bahwa `scanf` mengembalikan nilai `0` jika tipe data tidak cocok dan membiarkan karakter salah tetap berada di *standard input stream*, sehingga perlu dicek dengan `scanf(...) != 1` dan dikosongkan menggunakan perulangan `while (getchar() != '\n');`.
* **Bagian yang Diterima / Diubah / Ditolak:** Saya menerima teknik pengecekan nilai kembalian `scanf` dan pembersihan *buffer* `getchar()`, lalu menyesuaikannya pada input menu utama serta tiga input numerik di fungsi `tambahPeminjaman()`, sekaligus menambahkan batas lebar bacaan `%49s` dan `%29s` pada input string.
* **Cara Memeriksa Hasilnya:** Saya mengompilasi ulang `src/main.c` dengan GCC dan memasukkan karakter huruf maupun angka negatif pada menu utama serta formulir tambah data untuk memastikan program tidak *hang* dan meminta input ulang dengan benar.

### Interaksi 3: Audit Konsistensi Kode, Flowchart, dan Dokumentasi
* **Pertanyaan / Perintah (Prompt):** *"Periksa kesesuaian antara kode src/main.c, gambar flowchart, dan seluruh file dokumentasi Markdown agar tidak ada perbedaan nama fungsi atau angka ambang batas."*
* **Ringkasan Keluaran AI:** AI menemukan beberapa ketidaksinkronan penulisan di dokumentasi, seperti penyebutan 8 fungsi (seharusnya 9 fungsi), ambang batas tertulis Rp2.000.000 di laporan (di kode Rp5.000.000), serta penamaan label `Total Nilai Risiko Kritis` yang belum selaras dengan kondisi barang telat.
* **Bagian yang Diterima / Diubah / Ditolak:** Saya menerima hasil temuan tersebut dan memperbaiki seluruh rincian di file `README.md`, `docs/rancangan.md`, `docs/laporan.md`, `docs/pengujian.md`, dan `docs/catatan-proses.md` agar konsisten dengan `src/main.c` dan gambar *flowchart* yang sudah dibuat.
* **Cara Memeriksa Hasilnya:** Saya memeriksa ulang satu per satu nama prototipe fungsi di `src/main.c` terhadap tabel di `README.md` dan `docs/rancangan.md`, serta mencocokkan pesan keluaran terminal pada `docs/pengujian.md` dengan hasil eksekusi program.

---

## 3. Sumber Belajar Lain yang Digunakan
* Modul perkuliahan dan catatan praktikum mata kuliah Algoritma dan Pemrograman C (materi fungsi, array, `struct`, *Selection Sort*, dan *Linear Search*).
* Dokumentasi pustaka standar bahasa C (`<stdio.h>` dan `<string.h>`).