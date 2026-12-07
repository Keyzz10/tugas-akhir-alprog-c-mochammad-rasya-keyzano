# Rancangan dan Progres

## Flowchart :

![Flowchart](image/Flowchart%20Tugas%20Akhir%20Alpro.drawio.png)

Gambar Flowchart Lebih Jelas di : https://drive.google.com/file/d/1AEaFZNyAxe2YtfWM6ahLRhW82oP79MnF/view?usp=drive_link

---

Penggunaan `struct` di dalam sistem ini berfungsi untuk mengelompokkan berbagai atribut kos (nama, harga, jarak, fasilitas, dan skor) ke dalam satu kesatuan tipe data. Hal ini mempermudah pengelolaan data sekaligus membuat struktur kode lebih rapi.

Sistem yang saya buat memiliki 7 fungsi (Kecuali Main) yaitu terdiri dari:
1. Menampilkan tabel daftar kos, rata-rata harga, dan rekomendasi terbaik,
2. Menambah data kos baru dari input pengguna,
3. Mengurutkan kos dari skor tertinggi (menggunakan Bubble Sort),
4. Mencari kos berdasarkan kata kunci nama (menggunakan Linear Search),
5. Mengisi 5 data kos awal saat program dijalankan,
6. Menghitung skor rekomendasi (0–100) dari harga, jarak, dan fasilitas,
7. Membersihkan sisa input (tombol Enter/karakter salah) di memori.

---

## Kode NON FINAL :

```c
#include <stdio.h>
#include <string.h>

#define MAX_KOS 25

typedef struct {
  char nama[50];
  int harga;     
  float jarak;   
  int fasilitas; 
} Kos;

void bersihkanBuffer() {
  int c;
  while ((c = getchar()) != '\n' && c != EOF)
    ;
}

void isiDataContoh(Kos data[], int *n) {
  Kos contoh[3] = {
      {"Kos Melati", 750000, 0.8f, 7},
      {"Kos Cendana", 1200000, 0.3f, 9},
      {"Kos Putra Jaya", 600000, 2.5f, 6}
  };

  for (int i = 0; i < 3; i++) {
    data[i] = contoh[i];
  }
  *n = 3;
}

void tampilkanKos(Kos data[], int n) {
  if (n == 0) {
    printf("\nBelum ada data kos.\n");
    return;
  }

  printf("\n%-3s | %-18s | %-10s | %-7s | %-5s\n",
         "No", "Nama Kos", "Harga (Rp)", "Jarak", "Fasil");
  printf("-------------------------------------------------------\n");

  for (int i = 0; i < n; i++) {
    printf("%-3d | %-18s | %-10d | %-4.1f km | %-2d/10\n",
           i + 1, data[i].nama, data[i].harga, data[i].jarak, data[i].fasilitas);
  }
}

void tambahKos(Kos data[], int *n) {
  if (*n >= MAX_KOS) {
    printf("\nKapasitas penuh!\n");
    return;
  }

  Kos baru;
  printf("\nNama Kos: ");
  fgets(baru.nama, sizeof(baru.nama), stdin);
  baru.nama[strcspn(baru.nama, "\n")] = '\0';

  printf("Harga/bulan (Rp): ");
  scanf("%d", &baru.harga);

  printf("Jarak ke kampus (km): ");
  scanf("%f", &baru.jarak);

  printf("Skor fasilitas (1-10): ");
  scanf("%d", &baru.fasilitas);
  bersihkanBuffer();

  data[*n] = baru;
  (*n)++;
  printf("Data '%s' berhasil ditambahkan!\n", baru.nama);
}

int main() {
  Kos daftarKos[MAX_KOS];
  int jumlahKos = 0;
  int pilihan;

  isiDataContoh(daftarKos, &jumlahKos);

  do {
    printf("\nSISTEM REKOMENDASI KOS\n");
    printf("1. Tampilkan Daftar Kos\n");
    printf("2. Tambah Data Kos\n");
    printf("3. Urutkan Kos \n");
    printf("4. Cari Kos \n");
    printf("0. Keluar\n");
    printf("Pilih (0-4): ");
    scanf("%d", &pilihan);
    bersihkanBuffer();

    switch (pilihan) {
    case 1:
      tampilkanKos(daftarKos, jumlahKos);
      break;
    case 2:
      tambahKos(daftarKos, &jumlahKos);
      break;
    case 3:
    case 4:
      break;
    case 0:
      printf("Terima kasih!\n");
      break;
    default:
      printf("Pilihan tidak valid.\n");
    }
  } while (pilihan != 0);

  return 0;
}
```

---

## Kendala dan Upaya Perbaikan:

Validasi input angka masih rentan error (crash / data tidak valid). Pada kode non-final di atas, fungsi `scanf()` belum dilengkapi pengecekan kesalahan input. Jika pengguna tidak sengaja memasukkan huruf (misalnya "abc") saat diminta memilih menu. Selain itu, pengguna masih bisa memasukkan angka yang tidak masuk akal seperti harga negatif atau skor fasilitas di luar rentang 1–10.

1. **Menambahkan validasi `do-while` dengan pengecekan nilai `scanf()`:** Memeriksa apakah `scanf(...) != 1` (gagal membaca angka) atau nilainya di luar batas (misalnya `harga <= 0` atau `fasilitas < 1 || fasilitas > 10`).
2. **Memanggil `bersihkanBuffer()` saat input salah:** Jika pengguna salah ketik huruf, sisa karakter di buffer langsung dibuang sehingga program tidak macet dan dapat meminta input ulang dengan aman.