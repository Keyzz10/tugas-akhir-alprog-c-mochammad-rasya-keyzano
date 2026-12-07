Saya menggunakan AI dalam tugas ini. Bantuan yang saya peroleh adalah belajar mengenai beberapa kode yang saya masih bingung atau belum paham dalam menyusunnya dan AI membantu saya dalam pengetikan md karena saya jujur masih kaku untuk menjelaskan sistem ini serta saya juga belajar cara membuat md yang rapih dengan AI, Serta saya bantu menganalisis kesalahan kode saya dimana untuk mempermudah saya dalam proses debugging

bagian yang terpengaruh adalah bagian dokumen md dan beberapa kode sistem, saya dibantu AI untuk membuat sistem ini karena saya masih bingung dengan rancangan atau alur sebuah sistem bahasa c ini, jadi saya membahas atau mempelajarinya bersama AI Gemini untuk mengefisiensikan waktu pembuatan.

kontribusi saya adalah mengetik dokumen md sistem dan kode sistem secara maksimal walau masih ada error pada proses debugging jadi saya dibantu AI untuk memahami cara mengfix sebuah error tersebut.

dan cara saya memeriksa hasilnya adalah dengan mengasih skripnya ke ai dan cek tanpa dia fix atau betulkan jika ada error, jadi biar AI tidak membantu saya dalam implementasi kodenya jadi hanya perlu dikasih tau bagian error dan apa masalah yang didapat pada kode tersebut.

---

## Contoh Penggunaan Ai yang paling berpengaruh dalam tugas ini :

### 1. apa itu struct dalam bahasa pemrograman c? dan gimana cara untuk membuatnya buatkan contohnya saja, lalu ai menjawab,

struct (structure) dalam bahasa C adalah tipe data buatan sendiri yang digunakan untuk mengelompokkan beberapa variabel dengan tipe data yang berbeda ke dalam satu wadah.

Jika array hanya bisa menyimpan data dengan tipe yang sama (misalnya int semua), struct bisa menggabungkan int, float, dan char sekaligus untuk merepresentasikan satu objek—seperti data mahasiswa, buku, atau produk.

**Contoh Pembuatan dan Penggunaan struct**

```c
#include <stdio.h>
#include <string.h>

// 1. Mendefinisikan struct
struct Mahasiswa {
    char nama[50];
    int umur;
    float ipk;
};

int main() {
    // 2. Membuat variabel dari struct
    struct Mahasiswa mhs1;

    // 3. Mengisi nilai ke dalam anggota struct (pakai tanda titik '.')
    strcpy(mhs1.nama, "Budi Santoso"); // Gunakan strcpy untuk mengisi string
    mhs1.umur = 20;
    mhs1.ipk = 3.85;

    // 4. Menampilkan isi struct
    printf("Nama : %s\n", mhs1.nama);
    printf("Umur : %d tahun\n", mhs1.umur);
    printf("IPK  : %.2f\n", mhs1.ipk);

    return 0;
}
```

**Output:**

```text
Nama : Budi Santoso
Umur : 20 tahun
IPK  : 3.85
```

**Cara Inisialisasi Lebih Singkat**

Anda juga bisa langsung mengisi nilainya saat mendeklarasikan variabel, sesuai urutan deklarasi di dalam struct:

```c
struct Mahasiswa mhs2 = {"Siti Aminah", 21, 3.92};
```

---

### 2. Kenapa saat memilih menu 'Tambah Data Kos', lalu input 'Nama Kos' itu langsung terlewati otomatis tanpa mengetik, dan fungsi apa yang dipakai untuk mengatasinya?

Input Nama Kos langsung terlewati karena ada sisa karakter newline (`\n`) di dalam input buffer.

Saat Anda memilih menu dengan `scanf("%d", &pilihan);` lalu menekan Enter, `scanf` hanya mengambil angkanya saja dan meninggalkan karakter Enter (`\n`) di buffer. Ketika program lanjut ke input Nama Kos (menggunakan `fgets()` atau `scanf("%[^\n]")`), fungsi tersebut langsung membaca sisa `\n` tadi dan menganggap Anda sudah menekan Enter tanpa mengetik apa pun.

**Fungsi yang Dipakai untuk Mengatasinya**

- **`getchar()` (paling disarankan dan standar)**
  Dipakai tepat setelah `scanf` untuk membuang sisa `\n` dari buffer. Agar lebih aman terhadap spasi atau karakter sisa lain, bungkus dalam loop atau fungsi khusus:

  ```c
  void bersihkanBuffer() {
      int c;
      while ((c = getchar()) != '\n' && c != EOF);
  }
  ```

- **Spasi pada `scanf()` (alternatif jika tidak memakai `fgets`)**
  Tambahkan satu spasi sebelum `%` pada `scanf(" %[^\n]", namaKos);` agar `scanf` otomatis mengabaikan sisa `\n` atau spasi sebelumnya.

Hindari `fflush(stdin)` karena fungsi ini tidak standar untuk input di bahasa C (undefined behavior) dan sering tidak berfungsi di compiler modern atau sistem non-Windows.

---

### 3. bagaimana cara menghitung rumus atau bobot data dalam suatu data untuk melakukan rate tertentu dalam bahasa c?

Untuk menghitung rating atau skor rekomendasi dari data yang satuannya berbeda-beda (misalnya Rupiah, kilogram, dan jam), Anda tidak bisa langsung mengalikannya dengan bobot. Data harus dinormalisasi dulu ke skala 0.0 sampai 1.0, baru dikalikan dengan persentase bobotnya.

Secara umum, ada dua jenis rumus normalisasi yang dipakai:

- **Kriteria Cost (Makin kecil nilainya, makin bagus):**
  Contoh: harga, berat, atau waktu tempuh.

  $$\text{Poin} = \left(1 - \frac{\text{Nilai Data}}{\text{Batas Maksimal}}\right) \times \text{Bobot}$$

  (Jika hasilnya negatif karena data melebihi batas maksimal, paksa nilainya menjadi 0).

- **Kriteria Benefit (Makin besar nilainya, makin bagus):**
  Contoh: kapasitas baterai, skor ulasan, atau kecepatan.

  $$\text{Poin} = \left(\frac{\text{Nilai Data}}{\text{Nilai Maksimal}}\right) \times \text{Bobot}$$

**Contoh Penerapan dalam Bahasa C (Kasus Rating Laptop)**

Misalnya kita ingin membuat sistem skor rekomendasi laptop (skala 0–100) dengan aturan:
- Harga (Bobot 50% - Cost): Batas wajar maksimal Rp 15.000.000.
- Berat (Bobot 20% - Cost): Batas maksimal 3.0 kg.
- Daya Tahan Baterai (Bobot 30% - Benefit): Maksimal 15 jam.

```c
#include <stdio.h>

// Fungsi menghitung skor laptop berdasarkan 3 kriteria dengan satuan berbeda
float hitungSkorLaptop(int harga, float beratKg, int jamBaterai) {
    // 1. Kriteria Cost: Harga (makin murah makin dekat ke 50 poin)
    float poinHarga = (1.0f - (float)harga / 15000000.0f) * 50.0f;
    if (poinHarga < 0) {
        poinHarga = 0; // Cegah skor minus jika harga > 15 juta
    }

    // 2. Kriteria Cost: Berat (makin ringan makin dekat ke 20 poin)
    float poinBerat = (1.0f - beratKg / 3.0f) * 20.0f;
    if (poinBerat < 0) {
        poinBerat = 0; // Cegah skor minus jika berat > 3 kg
    }

    // 3. Kriteria Benefit: Baterai (makin awet makin dekat ke 30 poin)
    float poinBaterai = ((float)jamBaterai / 15.0f) * 30.0f;
    if (poinBaterai > 30.0f) {
        poinBaterai = 30.0f; // Batasi agar tidak melebihi bobot maksimal
    }

    // Total skor akhir (maksimal 100)
    return poinHarga + poinBerat + poinBaterai;
}

int main() {
    // Contoh: Laptop harga 9 juta, berat 1.5 kg, baterai 10 jam
    float skor = hitungSkorLaptop(9000000, 1.5f, 10);

    printf("Skor Rekomendasi Laptop: %.2f / 100\n", skor);
    return 0;
}
```

**Output:**

```text
Skor Rekomendasi Laptop: 50.00 / 100
```

(Rincian: Harga = 20.00 + Berat = 10.00 + Baterai = 20.00)

**Poin Penting di Bahasa C**
- **Type Casting `(float)`:** Wajib dipakai pada variabel `int` (seperti `(float)harga` dan `(float)jamBaterai`) sebelum dibagi. Tanpa ini, pembagian antar `int` di C akan dibulatkan ke bawah menjadi 0.
- **Penjaga Batas (`if < 0` dan `if > bobot`):** Penting agar data ekstrem (misalnya barang terlalu mahal atau baterai melebihi 15 jam) tidak merusak skala total skor 0–100.

### Terima kasih Gemini