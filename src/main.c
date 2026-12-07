#include <stdio.h>
#include <string.h>

#define MAX_KOS 25

typedef struct {
  char nama[50];
  int harga;     // harga per bulan (Rp)
  float jarak;   // jarak ke kampus (km)
  int fasilitas; // skor fasilitas (1 - 10)
  float skor;    // skor rekomendasi (0 - 100)
} Kos;

void bersihkanBuffer();
float hitungSkor(int harga, float jarak, int fasilitas);
void isiDataContoh(Kos data[], int *n);
void tampilkanKos(Kos data[], int n);
void tambahKos(Kos data[], int *n);
void urutkanKos(Kos data[], int n);
void cariKos(Kos data[], int n);

void bersihkanBuffer() {
  int c;
  while ((c = getchar()) != '\n' && c != EOF)
    ;
}

// Hitung skor rekomendasi: 40% harga, 30% jarak, 30% fasilitas
float hitungSkor(int harga, float jarak, int fasilitas) {
  float pHarga = (1.0f - (float)harga / 2000000.0f) * 40.0f;
  if (pHarga < 0)
    pHarga = 0;

  float pJarak = (1.0f - jarak / 5.0f) * 30.0f;
  if (pJarak < 0)
    pJarak = 0;

  float pFasil = ((float)fasilitas / 10.0f) * 30.0f;
  return pHarga + pJarak + pFasil;
}

void isiDataContoh(Kos data[], int *n) {
  Kos contoh[5] = {{"Kos Melati", 750000, 0.8f, 7, 0},
                   {"Kos Cendana", 1200000, 0.3f, 9, 0},
                   {"Kos Putra Jaya", 600000, 2.5f, 6, 0},
                   {"Kos Harmoni", 950000, 1.2f, 8, 0},
                   {"Kos Mawar", 850000, 1.5f, 7, 0}};

  for (int i = 0; i < 5; i++) {
    data[i] = contoh[i];
    data[i].skor = hitungSkor(data[i].harga, data[i].jarak, data[i].fasilitas);
  }
  *n = 5;
}

void tampilkanKos(Kos data[], int n) {
  if (n == 0) {
    printf("\nBelum ada data kos.\n");
    return;
  }

  long totalHarga = 0;
  int indeksTerbaik = 0;

  printf("\n%-3s | %-18s | %-10s | %-7s | %-5s | %-6s\n", "No", "Nama Kos",
         "Harga (Rp)", "Jarak", "Fasil", "Skor");
  printf("---------------------------------------------------------------\n");

  for (int i = 0; i < n; i++) {
    printf("%-3d | %-18s | %-10d | %-4.1f km | %-2d/10 | %-6.1f\n", i + 1,
           data[i].nama, data[i].harga, data[i].jarak, data[i].fasilitas,
           data[i].skor);
    totalHarga += data[i].harga;
    if (data[i].skor > data[indeksTerbaik].skor) {
      indeksTerbaik = i;
    }
  }

  printf("---------------------------------------------------------------\n");
  printf("Rata-rata Harga: Rp %ld | Rekomendasi Terbaik: %s (%.1f)\n",
         totalHarga / n, data[indeksTerbaik].nama, data[indeksTerbaik].skor);
}

void tambahKos(Kos data[], int *n) {
  if (*n >= MAX_KOS) {
    printf("\nKapasitas penuh (maksimal %d data)!\n", MAX_KOS);
    return;
  }

  Kos baru;
  printf("\nNama Kos: ");
  fgets(baru.nama, sizeof(baru.nama), stdin);
  baru.nama[strcspn(baru.nama, "\n")] = '\0';

  do {
    printf("Harga/bulan (Rp, > 0): ");
    if (scanf("%d", &baru.harga) != 1 || baru.harga <= 0) {
      printf("Harga harus > 0!\n");
      bersihkanBuffer();
      baru.harga = -1;
    }
  } while (baru.harga <= 0);

  do {
    printf("Jarak ke kampus (km, >= 0): ");
    if (scanf("%f", &baru.jarak) != 1 || baru.jarak < 0) {
      printf("Jarak tidak boleh negatif!\n");
      bersihkanBuffer();
      baru.jarak = -1;
    }
  } while (baru.jarak < 0);

  do {
    printf("Skor fasilitas (1-10): ");
    if (scanf("%d", &baru.fasilitas) != 1 || baru.fasilitas < 1 ||
        baru.fasilitas > 10) {
      printf("Skor fasilitas harus 1-10!\n");
      bersihkanBuffer();
      baru.fasilitas = 0;
    }
  } while (baru.fasilitas < 1 || baru.fasilitas > 10);
  bersihkanBuffer();

  baru.skor = hitungSkor(baru.harga, baru.jarak, baru.fasilitas);
  data[*n] = baru;
  (*n)++;
  printf("Data '%s' berhasil ditambahkan! (Skor: %.1f)\n", baru.nama,
         baru.skor);
}

// Bubble Sort: urutkan berdasarkan skor tertinggi (descending)
void urutkanKos(Kos data[], int n) {
  if (n == 0) {
    printf("\nData kosong, tidak bisa diurutkan.\n");
    return;
  }

  for (int i = 0; i < n - 1; i++) {
    for (int j = 0; j < n - i - 1; j++) {
      if (data[j].skor < data[j + 1].skor) {
        Kos temp = data[j];
        data[j] = data[j + 1];
        data[j + 1] = temp;
      }
    }
  }

  printf("\nData berhasil diurutkan berdasarkan skor tertinggi!\n");
  tampilkanKos(data, n);
}

// Linear Search: cari berdasarkan kata kunci nama
void cariKos(Kos data[], int n) {
  if (n == 0) {
    printf("\nData kosong, tidak bisa mencari.\n");
    return;
  }

  char kunci[50];
  printf("\nMasukkan nama kos yang dicari: ");
  fgets(kunci, sizeof(kunci), stdin);
  kunci[strcspn(kunci, "\n")] = '\0';

  int ketemu = 0;
  printf("\nHasil pencarian '%s':\n", kunci);
  for (int i = 0; i < n; i++) {
    if (strstr(data[i].nama, kunci) != NULL) {
      printf("- %s | Rp %d/bln | %.1f km | Fasil %d/10 | Skor: %.1f\n",
             data[i].nama, data[i].harga, data[i].jarak, data[i].fasilitas,
             data[i].skor);
      ketemu = 1;
    }
  }

  if (!ketemu) {
    printf("Data kos tidak ditemukan.\n");
  }
}

int main() {
  Kos daftarKos[MAX_KOS];
  int jumlahKos = 0;
  int pilihan;

  isiDataContoh(daftarKos, &jumlahKos);

  do {
    printf("\n=== SISTEM REKOMENDASI KOS ===\n");
    printf("1. Tampilkan Daftar Kos & Rekap\n");
    printf("2. Tambah Data Kos\n");
    printf("3. Urutkan Kos (Skor Tertinggi)\n");
    printf("4. Cari Kos (Nama)\n");
    printf("0. Keluar\n");
    printf("Pilih (0-4): ");

    if (scanf("%d", &pilihan) != 1) {
      printf("Error: Input harus angka!\n");
      bersihkanBuffer();
      pilihan = -1;
      continue;
    }
    bersihkanBuffer();

    switch (pilihan) {
    case 1:
      tampilkanKos(daftarKos, jumlahKos);
      break;
    case 2:
      tambahKos(daftarKos, &jumlahKos);
      break;
    case 3:
      urutkanKos(daftarKos, jumlahKos);
      break;
    case 4:
      cariKos(daftarKos, jumlahKos);
      break;
    case 0:
      printf("Terima kasih!\n");
      break;
    default:
      printf("Pilihan tidak valid (0-4).\n");
    }
  } while (pilihan != 0);

  return 0;
}