#include <stdio.h>
#include <string.h>

#define MAX_PEGAWAI 10000
#define TARIF_NORMAL 25000
#define TARIF_LEMBUR 40000
#define JAM_NORMAL 8
#define BONUS_LEMBUR 50000

int id[MAX_PEGAWAI];
char nama[MAX_PEGAWAI][50];
int jamKerja[MAX_PEGAWAI];
int jamLembur[MAX_PEGAWAI];
int bonus[MAX_PEGAWAI];
int gaji[MAX_PEGAWAI];
int jumlahPegawai = 0;

//Prototype
int login();
void menu();
void inputPegawai();
void tampilTabel();
void sortGaji();
void sortLembur();
void pegawaiTeladan();
void rekapHarian();
void slipGaji();
void tukar(int a, int b);

//MAIN
int main() {
    int pilih;

    if (!login()) {
        printf("\nLogin gagal.\n");
        return 0;
    }

    do {
        menu();
        printf("Pilih menu: ");
        scanf("%d", &pilih);

        switch (pilih) {
            case 1: inputPegawai(); break;
            case 2: tampilTabel(); break;
            case 3: sortGaji(); tampilTabel(); break;
            case 4: sortLembur(); tampilTabel(); break;
            case 5: pegawaiTeladan(); break;
            case 6: rekapHarian(); break;
            case 7: slipGaji(); break;
            case 0: printf("\nKeluar dari aplikasi.\n"); break;
            default: printf("\nMenu tidak valid!\n");
        }

    } while (pilih != 0);

    return 0;
}

//LOGIN
int login() {
    char u[20], p[20];
    printf("=== LOGIN ADMIN ===\n");
    printf("Username: ");
    scanf("%s", u);
    printf("Password: ");
    scanf("%s", p);

    return (strcmp(u, "admin") == 0 && strcmp(p, "123") == 0);
}

//MENU
void menu() {
    printf("\n========================================\n");
    printf("   APLIKASI GAJI HARIAN PEGAWAI\n");
    printf("========================================\n");
    printf("1. Input Data Pegawai\n");
    printf("2. Tampilkan Tabel Gaji\n");
    printf("3. Urutkan Berdasarkan Gaji\n");
    printf("4. Urutkan Berdasarkan Lembur\n");
    printf("5. Pegawai Teladan\n");
    printf("6. Rekapitulasi Harian\n");
    printf("7. Slip Gaji Pegawai (ID)\n");
    printf("0. Keluar\n");
    printf("========================================\n");
}

//INPUT
void inputPegawai() {
    int i;

    printf("\nJumlah pegawai: ");
    scanf("%d", &jumlahPegawai);

    if (jumlahPegawai > MAX_PEGAWAI)
        jumlahPegawai = MAX_PEGAWAI;

    for (i = 0; i < jumlahPegawai; i++) {
        id[i] = i + 1;

        printf("\nPegawai ke-%d\n", id[i]);
        printf("Nama Pegawai : ");
        scanf(" %[^\n]", nama[i]);

        printf("Jam Kerja    : ");
        scanf("%d", &jamKerja[i]);

        if (jamKerja[i] > JAM_NORMAL) {
            jamLembur[i] = jamKerja[i] - JAM_NORMAL;
            gaji[i] = (JAM_NORMAL * TARIF_NORMAL) +
                      (jamLembur[i] * TARIF_LEMBUR);
        } else {
            jamLembur[i] = 0;
            gaji[i] = jamKerja[i] * TARIF_NORMAL;
        }

        bonus[i] = (jamLembur[i] >= 4) ? BONUS_LEMBUR : 0;
        gaji[i] += bonus[i];
    }
}

//TABEL UTAMA
void tampilTabel() {
    int i;

    if (jumlahPegawai == 0) {
        printf("\nBelum ada data.\n");
        return;
    }

    printf("\n==========================================================================\n");
    printf("| ID | Nama Pegawai        | Jam | Lembur | Bonus (Rp) | Total Gaji (Rp) |\n");
    printf("==========================================================================\n");

    for (i = 0; i < jumlahPegawai; i++) {
        printf("| %2d | %-19s | %3d | %6d | %10d | %15d |\n",
               id[i], nama[i], jamKerja[i],
               jamLembur[i], bonus[i], gaji[i]);
    }

    printf("==========================================================================\n");
}

//SLIP GAJI PER PEGAWAI
void slipGaji() {
    int cariID, i, found = 0;
    int gajiNormal, gajiLembur;

    if (jumlahPegawai == 0) {
        printf("\nBelum ada data pegawai.\n");
        return;
    }

    printf("\nMasukkan ID Pegawai: ");
    scanf("%d", &cariID);

    for (i = 0; i < jumlahPegawai; i++) {
        if (id[i] == cariID) {
            found = 1;

            gajiNormal = (jamKerja[i] >= JAM_NORMAL)
                          ? JAM_NORMAL * TARIF_NORMAL
                          : jamKerja[i] * TARIF_NORMAL;

            gajiLembur = jamLembur[i] * TARIF_LEMBUR;

            printf("\n==================== SLIP GAJI PEGAWAI ====================\n");
            printf("| Keterangan          | Nilai                             |\n");
            printf("===========================================================\n");
            printf("| ID Pegawai          | %-33d |\n", id[i]);
            printf("| Nama Pegawai        | %-33s |\n", nama[i]);
            printf("| Jam Kerja           | %-33d |\n", jamKerja[i]);
            printf("| Jam Lembur          | %-33d |\n", jamLembur[i]);
            printf("| Gaji Normal         | Rp %-30d |\n", gajiNormal);
            printf("| Gaji Lembur         | Rp %-30d |\n", gajiLembur);
            printf("| Bonus               | Rp %-30d |\n", bonus[i]);
            printf("===========================================================\n");
            printf("| TOTAL GAJI          | Rp %-30d |\n", gaji[i]);
            printf("===========================================================\n");
            break;
        }
    }

    if (!found) {
        printf("\nID Pegawai tidak ditemukan.\n");
    }
}

//SORT GAJI
void sortGaji() {
    int i, j;
    for (i = 0; i < jumlahPegawai - 1; i++)
        for (j = i + 1; j < jumlahPegawai; j++)
            if (gaji[i] < gaji[j])
                tukar(i, j);
}

//SORT LEMBUR
void sortLembur() {
    int i, j;
    for (i = 0; i < jumlahPegawai - 1; i++)
        for (j = i + 1; j < jumlahPegawai; j++)
            if (jamLembur[i] < jamLembur[j])
                tukar(i, j);
}

//TUKAR DATA
void tukar(int a, int b) {
    int t;
    char tn[50];

    t = id[a]; id[a] = id[b]; id[b] = t;
    t = jamKerja[a]; jamKerja[a] = jamKerja[b]; jamKerja[b] = t;
    t = jamLembur[a]; jamLembur[a] = jamLembur[b]; jamLembur[b] = t;
    t = bonus[a]; bonus[a] = bonus[b]; bonus[b] = t;
    t = gaji[a]; gaji[a] = gaji[b]; gaji[b] = t;

    strcpy(tn, nama[a]);
    strcpy(nama[a], nama[b]);
    strcpy(nama[b], tn);
}

//PEGAWAI TELADAN
void pegawaiTeladan() {
    int i, idx = 0;

    for (i = 1; i < jumlahPegawai; i++)
        if (jamLembur[i] > jamLembur[idx] ||
           (jamLembur[i] == jamLembur[idx] && gaji[i] > gaji[idx]))
            idx = i;

    printf("\n===========================================================\n");
    printf("| ID | Nama Pegawai        | Jam Lembur | Total Gaji (Rp) |\n");
    printf("===========================================================\n");
    printf("| %2d | %-19s | %10d | %15d |\n",
           id[idx], nama[idx], jamLembur[idx], gaji[idx]);
    printf("===========================================================\n");
}

//REKAP
void rekapHarian() {
    int i, totalGaji = 0, totalJam = 0, totalLembur = 0;

    for (i = 0; i < jumlahPegawai; i++) {
        totalGaji += gaji[i];
        totalJam += jamKerja[i];
        totalLembur += jamLembur[i];
    }

    printf("\n============================================\n");
    printf("| Keterangan           | Nilai             |\n");
    printf("============================================\n");
    printf("| Jumlah Pegawai       | %-17d |\n", jumlahPegawai);
    printf("| Total Jam Kerja      | %-17d |\n", totalJam);
    printf("| Total Jam Lembur     | %-17d |\n", totalLembur);
    printf("| Total Gaji Dibayar   | Rp %-14d |\n", totalGaji);
    printf("============================================\n");
}
