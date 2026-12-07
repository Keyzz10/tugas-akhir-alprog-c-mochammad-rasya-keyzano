# Sistem Rekomendasi Tempat Kos Berbasis Terminal (C)

> Identitas :
> - Nama Lengkap: Mochammad Rasya Keyzano
> - Kelas: MKB 1B
> - Mata Kuliah : Algoritma dan Pemrograman C

---

## 1. Ringkasan Masalah, Pengguna, Solusi, dan Batasan

- **Masalah**: Saat mencari kos, mahasiswa biasanya mengumpulkan informasi dari berbagai sumber yaitu (brosur, survei langsung, atau grup obrolan) lalu mencatatnya di catatan ponsel atau hanya mengandalkan ingatan. Kesulitan ini muncul ketika harus membandingkan banyak pilihan sekaligus berdasarkan beberapa kriteria yang saling bikin perbandingan: harga sewa bulanan, jarak ke kampus, dan kelengkapan fasilitas. Tanpa perhitungan yang konsisten, keputusan sering kali terasa subjektif dan memakan waktu lama.
- **Calon Pengguna**: Calon pengguna utama program ini adalah seseorang yang sedang mencari kos atau mahasiswa yang sedang membandingkan beberapa alternatif kos sebelum menentukan pilihan.
- **Solusi**: Program berbasis terminal berbahasa C ini membantu pengguna mencatat daftar pilihan kos ke dalam satu tempat terstruktur, dan menghitung skor rekomendasi otomatis (0–100) secara objektif berdasarkan bobot: harga (40%), jarak ke kampus (30%), dan skor fasilitas (30%), serta menyajikan rekap statistik berupa rata-rata harga kos dan rekomendasi terbaik.
- **Batasan**:
  - Data disimpan di memori sementara (*array* berkapasitas maksimal 25 data) dan belum menggunakan penyimpanan file/basis data permanen.
  - Pencarian nama kos bersifat *case-sensitive* (peka huruf besar/kecil) menggunakan pencocokan *substring*.
  - Skor rekomendasi menggunakan rumus pembobotan tetap (harga acuan maksimal Rp2.000.000, jarak acuan maksimal 5 km, fasilitas skala 1–10).

---

## 2. Daftar Fitur & Pemetaan Konsep

### Daftar Fitur
1. **Tampilkan Daftar Kos & Rekap**: Menampilkan seluruh data kos beserta skor rekomendasi, rata-rata harga bulanan, dan kos dengan skor tertinggi.
2. **Tambah Data Kos**: Menambahkan data kos baru dengan validasi kapasitas penuh serta rentang nilai (harga > 0, jarak ≥ 0, fasilitas 1–10).
3. **Urutkan Kos (*Sorting*)**: Mengurutkan daftar kos berdasarkan **Skor Rekomendasi Tertinggi** (*descending*).
4. **Cari Kos Berdasarkan Nama (*Searching*)**: Mencari kos berdasarkan kata kunci nama kos.
5. **Keluar Program**: Mengakhiri sesi menu berulang dengan aman.

### Pemetaan Konsep & Lokasi Kode (`src/main.c`)

| Konsep | Implementasi | Lokasi di [`src/main.c`](src/main.c) |
| :--- | :--- | :--- |
| **Array of Struct** | `typedef struct { ... } Kos;` dan `Kos daftarKos[MAX_KOS];` (`MAX_KOS = 25`) | Baris 4, 6–12, 23 |
| **Fungsi: Buffer Cleaner** | `bersihkanBuffer()` untuk membersihkan sisa karakter input `stdin` | Baris 59–62 |
| **Fungsi: Pengolahan Data** | `hitungSkor()` menghitung skor dengan berbobot (40% harga, 30% jarak, 30% fasilitas) | Baris 65–74 |
| **Fungsi: Data Contoh** | `isiDataContoh()` memuat 5 data simulasi kos saat program dimulai | Baris 76–90 |
| **Fungsi: Tampil & Rekap** | `tampilkanKos()` menampilkan tabel dan menghitung rata-rata harga serta kos terbaik | Baris 92–118 |
| **Fungsi: Input & Validasi** | `tambahKos()` menambah data baru dengan validasi kapasitas dan rentang nilai | Baris 120–163 |
| **Sorting (Bubble Sort)** | `urutkanKos()` mengurutkan data berdasarkan skor rekomendasi tertinggi | Baris 166–184 |
| **Searching (Linear Search)** | `cariKos()` mencari kecocokan kata kunci pada field `nama` menggunakan `strstr()` | Baris 187–212 |

---

## 3. Lingkungan Pengujian, Kompilasi, dan Cara Menjalankan

- **Sistem Operasi**: Windows
- **Compiler**: GCC (MinGW) / C99 atau lebih baru
- **Perintah Kompilasi**:
  ```bash
  gcc -Wall -Wextra -o main src/main.c
  ```
- **Cara Menjalankan**:
  - Windows (PowerShell / CMD):
    ```powershell
    .\main.exe
    ```
  - Linux / macOS:
    ```bash
    ./main
    ```

### Contoh Penggunaan Singkat
```text
=== SISTEM REKOMENDASI KOS ===
1. Tampilkan Daftar Kos & Rekap
2. Tambah Data Kos
3. Urutkan Kos (Skor Tertinggi)
4. Cari Kos (Nama)
0. Keluar
Pilih (0-4): 1

No  | Nama Kos           | Harga (Rp) | Jarak   | Fasil | Skor
---------------------------------------------------------------
1   | Kos Melati         | 750000     | 0.8  km | 7 /10 | 71.2
2   | Kos Cendana        | 1200000    | 0.3  km | 9 /10 | 71.2
3   | Kos Putra Jaya     | 600000     | 2.5  km | 6 /10 | 61.0
4   | Kos Harmoni        | 950000     | 1.2  km | 8 /10 | 67.8
5   | Kos Mawar          | 850000     | 1.5  km | 7 /10 | 65.0
---------------------------------------------------------------
Rata-rata Harga: Rp 870000 | Rekomendasi Terbaik: Kos Melati (71.2)

=== SISTEM REKOMENDASI KOS ===
1. Tampilkan Daftar Kos & Rekap
2. Tambah Data Kos
3. Urutkan Kos (Skor Tertinggi)
4. Cari Kos (Nama)
0. Keluar
Pilih (0-4): 2

Nama Kos: kos mawar
Harga/bulan (Rp, > 0): 500000
Jarak ke kampus (km, >= 0): 1
Skor fasilitas (1-10): 8
Data 'kos mawar' berhasil ditambahkan! (Skor: 78.0)

=== SISTEM REKOMENDASI KOS ===
1. Tampilkan Daftar Kos & Rekap
2. Tambah Data Kos
3. Urutkan Kos (Skor Tertinggi)
4. Cari Kos (Nama)
0. Keluar
Pilih (0-4): 3

Data berhasil diurutkan berdasarkan skor tertinggi!

No  | Nama Kos           | Harga (Rp) | Jarak   | Fasil | Skor
---------------------------------------------------------------
1   | kos mawar          | 500000     | 1.0  km | 8 /10 | 78.0
2   | Kos Melati         | 750000     | 0.8  km | 7 /10 | 71.2
3   | Kos Cendana        | 1200000    | 0.3  km | 9 /10 | 71.2
4   | Kos Harmoni        | 950000     | 1.2  km | 8 /10 | 67.8
5   | Kos Mawar          | 850000     | 1.5  km | 7 /10 | 65.0
6   | Kos Putra Jaya     | 600000     | 2.5  km | 6 /10 | 61.0
---------------------------------------------------------------
Rata-rata Harga: Rp 808333 | Rekomendasi Terbaik: kos mawar (78.0)

=== SISTEM REKOMENDASI KOS ===
1. Tampilkan Daftar Kos & Rekap
2. Tambah Data Kos
3. Urutkan Kos (Skor Tertinggi)
4. Cari Kos (Nama)
0. Keluar
```

Program langsung menampilkan 5 data kos contoh beserta skor rekomendasi, rata-rata harga, dan rekomendasi terbaiknya.

---

## 4. Dokumentasi Proyek

- [Usulan Masalah](docs/usulan-masalah.md)
- [Rancangan Program](docs/rancangan.md)
- [Laporan Akhir](docs/laporan.md)
- [Pengujian Program](docs/pengujian.md)
- [Catatan Proses](docs/catatan-proses.md)
- [Pernyataan Penggunaan AI](docs/penggunaan-ai.md)

---

## 5. Video Presentasi

- **Tautan Video (maks. 3 menit)**: `[Isi Link Video YouTube (Unlisted) / Google Drive yang dapat diakses publik]`

---

## 6. Keterbatasan & Sumber Pustaka

- Keterbatasan: Data tidak tersimpan ke file setelah program ditutup; fitur edit/hapus data belum tersedia; pencarian nama masih *case-sensitive*.
- Menggunakan library Standar C yaitu:
  - `<stdio.h>` untuk fungsi input/output (`printf`, `scanf`, `fgets`, `getchar`).
  - `<string.h>` untuk manipulasi dan pencarian string (`strcspn`, `strstr`).