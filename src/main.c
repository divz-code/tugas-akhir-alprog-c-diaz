#include <stdio.h>
#include <string.h>

#define MAX_DATA 20

struct Peminjaman {
    char namaPeminjam[50];
    char namaBarang[50];
    char kategori[30];
    double nilaiAset;
    int lamaPinjam;
    int batasHari;
    int telat;
    char statusRisiko[20];
};

// Prototipe Fungsi
int hitungHariTelat(int lamaPinjam, int batasHari);
void tentukanStatusRisiko(struct Peminjaman daftarPinjam[], int indeks);
void inisialisasiDataContoh(struct Peminjaman daftarPinjam[], int *jumlahData);
int cekKelayakanPeminjam(struct Peminjaman daftarPinjam[], int jumlahData, char namaPeminjam[]);
void tambahPeminjaman(struct Peminjaman daftarPinjam[], int *jumlahData);
void tampilkanSemuaData(struct Peminjaman daftarPinjam[], int jumlahData);
void laporanEvaluasiAset(struct Peminjaman daftarPinjam[], int jumlahData);
void urutkanPrioritasPenagihan(struct Peminjaman daftarPinjam[], int jumlahData);
void cariDataPeminjaman(struct Peminjaman daftarPinjam[], int jumlahData);

int main(void) {
    struct Peminjaman daftarPinjam[MAX_DATA];
    int jumlahData = 0;
    int pilihan = 0;

    inisialisasiDataContoh(daftarPinjam, &jumlahData);

    do {
        printf("\n=== SISTEM RISIKO INVENTARIS UKM ===\n");
        printf("1. Tambah Peminjaman\n");
        printf("2. Lihat Daftar & Status\n");
        printf("3. Laporan Evaluasi Aset\n");
        printf("4. Urutkan Prioritas\n");
        printf("5. Cari Data\n");
        printf("0. Keluar\n");
        printf("Pilih menu: ");

        if (scanf("%d", &pilihan) != 1) {
            while (getchar() != '\n');
            printf("\nInput harus berupa angka!\n");
            pilihan = -1;
            continue;
        }
        while (getchar() != '\n');

        switch (pilihan) {
            case 1:
                tambahPeminjaman(daftarPinjam, &jumlahData);
                break;
            case 2:
                tampilkanSemuaData(daftarPinjam, jumlahData);
                break;
            case 3:
                laporanEvaluasiAset(daftarPinjam, jumlahData);
                break;
            case 4:
                urutkanPrioritasPenagihan(daftarPinjam, jumlahData);
                break;
            case 5:
                cariDataPeminjaman(daftarPinjam, jumlahData);
                break;
            case 0:
                printf("\nProgram Selesai\n");
                break;
            default:
                printf("\nPilihan Tidak Valid!\n");
        }
    } while (pilihan != 0);

    return 0;
}

// Fungsi 1: Menghitung keterlambatan (murni perhitungan tanpa printf/scanf)
int hitungHariTelat(int lamaPinjam, int batasHari) {
    if (lamaPinjam > batasHari) {
        return lamaPinjam - batasHari;
    } else {
        return 0;
    }
}

// Fungsi 2: Menentukan status risiko pada elemen array ke-indeks
void tentukanStatusRisiko(struct Peminjaman daftarPinjam[], int indeks) {
    int telat = hitungHariTelat(daftarPinjam[indeks].lamaPinjam, daftarPinjam[indeks].batasHari);
    daftarPinjam[indeks].telat = telat;

    if (telat > 3 || (telat > 0 && daftarPinjam[indeks].nilaiAset >= 5000000)) {
        strcpy(daftarPinjam[indeks].statusRisiko, "KRITIS");
    } else if (telat > 0) {
        strcpy(daftarPinjam[indeks].statusRisiko, "WASPADA");
    } else {
        strcpy(daftarPinjam[indeks].statusRisiko, "AMAN");
    }
}

// Fungsi 3: Mengisi 5 data contoh awal
void inisialisasiDataContoh(struct Peminjaman daftarPinjam[], int *jumlahData) {
    strcpy(daftarPinjam[0].namaPeminjam, "Kim");
    strcpy(daftarPinjam[0].namaBarang, "Proyektor_Epson");
    strcpy(daftarPinjam[0].kategori, "Elektronik");
    daftarPinjam[0].nilaiAset = 6500000;
    daftarPinjam[0].lamaPinjam = 8;
    daftarPinjam[0].batasHari = 3;
    tentukanStatusRisiko(daftarPinjam, 0);

    strcpy(daftarPinjam[1].namaPeminjam, "Seo");
    strcpy(daftarPinjam[1].namaBarang, "Kamera_DSLR");
    strcpy(daftarPinjam[1].kategori, "Multimedia");
    daftarPinjam[1].nilaiAset = 7200000;
    daftarPinjam[1].lamaPinjam = 5;
    daftarPinjam[1].batasHari = 5;
    tentukanStatusRisiko(daftarPinjam, 1);

    strcpy(daftarPinjam[2].namaPeminjam, "Nam");
    strcpy(daftarPinjam[2].namaBarang, "Speaker_JBL");
    strcpy(daftarPinjam[2].kategori, "Audio");
    daftarPinjam[2].nilaiAset = 3500000;
    daftarPinjam[2].lamaPinjam = 6;
    daftarPinjam[2].batasHari = 4;
    tentukanStatusRisiko(daftarPinjam, 2);

    strcpy(daftarPinjam[3].namaPeminjam, "Mo");
    strcpy(daftarPinjam[3].namaBarang, "Tripod_Takara");
    strcpy(daftarPinjam[3].kategori, "Aksesoris");
    daftarPinjam[3].nilaiAset = 450000;
    daftarPinjam[3].lamaPinjam = 2;
    daftarPinjam[3].batasHari = 7;
    tentukanStatusRisiko(daftarPinjam, 3);

    strcpy(daftarPinjam[4].namaPeminjam, "Jong");
    strcpy(daftarPinjam[4].namaBarang, "Mic_Wireless");
    strcpy(daftarPinjam[4].kategori, "Audio");
    daftarPinjam[4].nilaiAset = 4800000;
    daftarPinjam[4].lamaPinjam = 9;
    daftarPinjam[4].batasHari = 3;
    tentukanStatusRisiko(daftarPinjam, 4);

    *jumlahData = 5;
}

// Fungsi 4: Cek kelayakan peminjam (mengembalikan 1 jika ditolak/blacklist, 0 jika layak)
int cekKelayakanPeminjam(struct Peminjaman daftarPinjam[], int jumlahData, char namaPeminjam[]) {
    int pinjamAktif = 0;
    int punyaTanggunganTelat = 0;

    for (int i = 0; i < jumlahData; i++) {
        if (strcmp(daftarPinjam[i].namaPeminjam, namaPeminjam) == 0) {
            pinjamAktif++;
            if (daftarPinjam[i].telat > 0) {
                punyaTanggunganTelat = 1;
            }
        }
    }

    if (punyaTanggunganTelat == 1 || pinjamAktif >= 2) {
        return 1; // Ditolak
    } else {
        return 0; // Layak meminjam
    }
}

// Fungsi 5: Tambah peminjaman sesuai Flowchart 2
void tambahPeminjaman(struct Peminjaman daftarPinjam[], int *jumlahData) {
    if (*jumlahData >= MAX_DATA) {
        printf("\nKapasitas penyimpanan penuh!\n");
        return;
    }

    char namaPeminjam[50];
    printf("\n--- Tambah Peminjaman Baru ---\n");
    printf("Nama Peminjam (tanpa spasi): ");
    scanf("%49s", namaPeminjam);
    while (getchar() != '\n');

    if (cekKelayakanPeminjam(daftarPinjam, *jumlahData, namaPeminjam) == 1) {
        printf("\nDITOLAK (Blacklist): Masih ada tunggakan / batas kuota tercapai!\n");
        return;
    }

    int indeksBaru = *jumlahData;
    strcpy(daftarPinjam[indeksBaru].namaPeminjam, namaPeminjam);

    int valid = 0;
    while (valid == 0) {
        printf("Nama Barang (gunakan _ untuk spasi): ");
        scanf("%49s", daftarPinjam[indeksBaru].namaBarang);
        while (getchar() != '\n');

        printf("Kategori Barang                    : ");
        scanf("%29s", daftarPinjam[indeksBaru].kategori);
        while (getchar() != '\n');

        printf("Nilai Aset (Rp)                    : ");
        if (scanf("%lf", &daftarPinjam[indeksBaru].nilaiAset) != 1) {
            while (getchar() != '\n');
            printf("\nInput nilai aset harus berupa angka, ulangi!\n\n");
            continue;
        }
        while (getchar() != '\n');

        printf("Lama Pinjam (hari)                 : ");
        if (scanf("%d", &daftarPinjam[indeksBaru].lamaPinjam) != 1) {
            while (getchar() != '\n');
            printf("\nInput lama pinjam harus berupa angka, ulangi!\n\n");
            continue;
        }
        while (getchar() != '\n');

        printf("Batas Hari Pinjam                  : ");
        if (scanf("%d", &daftarPinjam[indeksBaru].batasHari) != 1) {
            while (getchar() != '\n');
            printf("\nInput batas hari harus berupa angka, ulangi!\n\n");
            continue;
        }
        while (getchar() != '\n');

        if (daftarPinjam[indeksBaru].nilaiAset <= 0 ||
            daftarPinjam[indeksBaru].lamaPinjam < 0 ||
            daftarPinjam[indeksBaru].batasHari <= 0) {
            printf("\nInput angka di luar rentang valid, ulangi!\n\n");
        } else {
            valid = 1;
        }
    }

    tentukanStatusRisiko(daftarPinjam, indeksBaru);
    (*jumlahData)++;
    printf("\nData peminjaman berhasil disimpan!\n");
}

// Fungsi 6: Tampilkan semua data (Flowchart 1 Menu 2)
void tampilkanSemuaData(struct Peminjaman daftarPinjam[], int jumlahData) {
    if (jumlahData == 0) {
        printf("\nData masih kosong!\n");
        return;
    }

    printf("\n=== DAFTAR PEMINJAMAN & STATUS RISIKO ===\n");
    for (int i = 0; i < jumlahData; i++) {
        printf("%d. %s | %s (%s) | Nilai: Rp%.0f | Pinjam: %d/%d hr | Telat: %d hr | Status: %s\n",
               i + 1,
               daftarPinjam[i].namaPeminjam,
               daftarPinjam[i].namaBarang,
               daftarPinjam[i].kategori,
               daftarPinjam[i].nilaiAset,
               daftarPinjam[i].lamaPinjam,
               daftarPinjam[i].batasHari,
               daftarPinjam[i].telat,
               daftarPinjam[i].statusRisiko);
    }
}

// Fungsi 7: Laporan Evaluasi Aset (Flowchart 3)
void laporanEvaluasiAset(struct Peminjaman daftarPinjam[], int jumlahData) {
    if (jumlahData == 0) {
        printf("\nBelum ada data peminjaman!\n");
        return;
    }

    double totalNilaiAset = 0;
    double totalNilaiTelat = 0;
    int jumlahTelat = 0;
    int i = 0;

    while (i < jumlahData) {
        totalNilaiAset = totalNilaiAset + daftarPinjam[i].nilaiAset;
        if (daftarPinjam[i].telat > 0) {
            jumlahTelat++;
            totalNilaiTelat = totalNilaiTelat + daftarPinjam[i].nilaiAset;
        }
        i++;
    }

    printf("\n=== REKAP EVALUASI ASET ===\n");
    printf("Total Nilai Aset di Luar : Rp %.0f\n", totalNilaiAset);
    printf("Total Nilai Aset Telat   : Rp %.0f\n", totalNilaiTelat);
    printf("Jumlah Barang Telat      : %d barang\n", jumlahTelat);
}

// Fungsi 8: Selection Sort (Flowchart 4)
void urutkanPrioritasPenagihan(struct Peminjaman daftarPinjam[], int jumlahData) {
    if (jumlahData == 0) {
        printf("\nData masih kosong!\n");
        return;
    }

    int i = 0;
    while (i < jumlahData - 1) {
        int idxMax = i;
        int j = i + 1;

        while (j < jumlahData) {
            if (daftarPinjam[j].telat > daftarPinjam[idxMax].telat ||
               (daftarPinjam[j].telat == daftarPinjam[idxMax].telat &&
                daftarPinjam[j].nilaiAset > daftarPinjam[idxMax].nilaiAset)) {
                idxMax = j;
            }
            j++;
        }

        if (idxMax != i) {
            struct Peminjaman temp = daftarPinjam[i];
            daftarPinjam[i] = daftarPinjam[idxMax];
            daftarPinjam[idxMax] = temp;
        }
        i++;
    }

    printf("\nData berhasil diurutkan berdasarkan prioritas penagihan!\n");
    tampilkanSemuaData(daftarPinjam, jumlahData);
}

// Fungsi 9: Sequential / Linear Search (Flowchart 1 Menu 5)
void cariDataPeminjaman(struct Peminjaman daftarPinjam[], int jumlahData) {
    if (jumlahData == 0) {
        printf("\nData masih kosong!\n");
        return;
    }

    char kataKunci[50];
    printf("\nMasukkan Nama Peminjam atau Nama Barang (persis): ");
    scanf("%49s", kataKunci);
    while (getchar() != '\n');

    int ditemukan = 0;
    printf("\n--- Hasil Pencarian ---\n");
    for (int i = 0; i < jumlahData; i++) {
        if (strcmp(daftarPinjam[i].namaPeminjam, kataKunci) == 0 ||
            strcmp(daftarPinjam[i].namaBarang, kataKunci) == 0) {
            printf("- %s | %s (%s) | Nilai: Rp%.0f | Telat: %d hr | Status: %s\n",
                   daftarPinjam[i].namaPeminjam,
                   daftarPinjam[i].namaBarang,
                   daftarPinjam[i].kategori,
                   daftarPinjam[i].nilaiAset,
                   daftarPinjam[i].telat,
                   daftarPinjam[i].statusRisiko);
            ditemukan = 1;
        }
    }

    if (ditemukan == 0) {
        printf("Data tidak ditemukan!\n");
    }
}