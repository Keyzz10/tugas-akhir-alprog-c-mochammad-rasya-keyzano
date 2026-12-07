## A. Analisis Masalah
Mahasiswa—terutama mahasiswa baru atau perantau—sering mengalami kesulitan saat memilih tempat kos di sekitar kampus. Pilihan kos sangat banyak, namun masing-masing memiliki keunggulan dan kekurangan yang berbeda-beda (ada yang murah tetapi jauh, ada yang dekat tetapi fasilitasnya minim, atau fasilitas lengkap tetapi harganya mahal).

Selama ini, perbandingan masih dilakukan secara manual (mencatat di kertas, notes HP, atau sekadar mengingat-ingat), sehingga penilaian menjadi subjektif, memakan waktu, dan berisiko salah pilih. Oleh karena itu, dibutuhkan sebuah program sederhana yang dapat menyimpan data kos, menghitung skor rekomendasi secara objektif berdasarkan kriteria utama (harga, jarak, dan fasilitas), serta mempermudah pencarian dan pengurutan pilihan terbaik.

## B. Bukti Empathize
Pengguna sistem ini adalah seorang mahasiswa atau seseorang yang sedang mencari kos dekat temat dia bekerja,bersekolah atau kuliah. Sistem ini hadir untuk membantu menyelesaikan permasalahan tersebut, jadi untuk mencoba sistem ini saya menanyakan ke teman teman terdekat saya dia kos dimana dan apa fasilitas yang didapat serta berapa harganya kos tersebut, dan nanti hasilnya akan muncul manakah kost yang terbaik dari segi harga,kualitas, dan fasilitas.

## C. Solusi dan Batasan
Sebagai solusi atas permasalahan di atas, dirancanglah Sistem Rekomendasi Kos berbasis Command Line Interface (CLI) menggunakan bahasa pemrograman C. Program ini memungkinkan pengguna untuk mengelola daftar kos, menambahkan data kos baru, melihat rekap rata-rata harga serta rekomendasi terbaik, mengurutkan kos dari skor tertinggi (Bubble Sort), dan mencari kos berdasarkan nama (Linear Search).

Untuk memberikan penilaian yang objektif, sistem menerapkan perhitungan skor otomatis (skala 0–100) dengan pembobotan:

- 40% Harga (semakin murah semakin tinggi skornya, dengan batas acuan Rp 2.000.000/bulan).
- 30% Jarak (semakin dekat ke kampus semakin tinggi skornya, dengan batas acuan 5 km).
- 30% Fasilitas (berdasarkan skor penilaian 1–10).

## D. Batasan Program
Agar ruang lingkup pengembangan tetap terfokus, program ini memiliki beberapa batasan sebagai berikut:

1. Kapasitas Data Terbatas: Sistem hanya dapat menampung maksimal 25 data kos (MAX_KOS 25).
2. Penyimpanan Sementara (In-Memory): Data disimpan di dalam array memori (RAM), belum terhubung ke database atau file eksternal (.txt/.csv), sehingga data tambahan akan hilang saat program ditutup.
3. Antarmuka Berbasis Teks (CLI): Program dijalankan melalui terminal/konsol dan belum memiliki antarmuka grafis (GUI).
4. Pencarian Sensitif Huruf Besar/Kecil (Case-Sensitive): Fitur pencarian nama kos menggunakan fungsi strstr(), sehingga pencarian membedakan huruf kapital dan huruf kecil.
5. Belum Ada Fitur Ubah dan Hapus: Pengguna baru dapat melihat, menambah, mengurutkan, dan mencari data kos (belum tersedia fitur edit atau delete).

## E. Algoritma (Alur Utama Program)
Alur utama program adalah sebagai berikut:
1. Inisialisasi Data: Saat program dijalankan, sistem otomatis memuat 5 data kos contoh (isiDataContoh) beserta skor rekomendasinya ke dalam array daftarKos.
2. Menampilkan Menu Utama: Program masuk ke dalam perulangan do-while untuk menampilkan 5 pilihan menu (Tampilkan Daftar Kos, Tambah Data Kos, Urutkan Kos, Cari Kos, dan Keluar).
3. Validasi Input Menu: Program membaca pilihan pengguna (0–4). Jika pengguna salah memasukkan huruf atau angka di luar rentang, program menampilkan pesan error, membersihkan input buffer (bersihkanBuffer), dan meminta input ulang.
4. Eksekusi Fitur (switch-case):
   - Menu 1 (tampilkanKos): Menampilkan seluruh data kos dalam bentuk tabel, lalu menghitung dan menampilkan rata-rata harga serta kos dengan skor tertinggi.
   - Menu 2 (tambahKos): Meminta input nama, harga, jarak, dan skor fasilitas (dengan validasi agar angka valid), menghitung skor otomatis (hitungSkor), lalu menyimpannya ke array.
   - Menu 3 (urutkanKos): Mengurutkan daftar kos dari skor tertinggi ke terendah menggunakan algoritma Bubble Sort, lalu langsung menampilkan hasil tabelnya.
   - Menu 4 (cariKos): Meminta kata kunci nama kos, mencarinya satu per satu menggunakan Linear Search, lalu menampilkan data yang cocok.
5. Keluar Program: Jika pengguna memilih Menu 0, perulangan berhenti, program menampilkan pesan "Terima kasih!", dan eksekusi selesai.

## F. Rancangan Data
Untuk menyimpan dan mengelola informasi kos secara terstruktur, program menggunakan tipe data bentukan (`struct`) bernama `Kos` yang dikombinasikan dengan *array of struct* sebagai media penyimpanan utama di memori.

### 1. Struktur Data (`struct Kos`)
Setiap satu data kos memiliki 5 atribut yang dikelompokkan dalam satu `struct`:

| Nama Atribut | Tipe Data | Batasan / Rentang | Keterangan |
| :--- | :--- | :--- | :--- |
| `nama` | `char[50]` | Maksimal 49 karakter | Menyimpan nama kos (mendukung spasi). |
| `harga` | `int` | `> 0` | Harga sewa kos per bulan dalam satuan Rupiah (Rp). |
| `jarak` | `float` | `>= 0` | Jarak lokasi kos ke kampus dalam satuan kilometer (km). |
| `fasilitas` | `int` | `1 – 10` | Skor kelengkapan fasilitas kos. |
| `skor` | `float` | `0.0 – 100.0` | Nilai rekomendasi hasil perhitungan otomatis (`hitungSkor`). |

### 2. Variabel Penyimpanan Utama
Di dalam fungsi `main()`, data dikelola menggunakan konstanta dan variabel berikut:
- **`MAX_KOS`** (`#define MAX_KOS 25`): Konstanta batas maksimal kapasitas penyimpanan, yaitu 25 data kos.
- **`daftarKos[MAX_KOS]`** (`Kos`): *Array of struct* yang menampung seluruh daftar data kos selama program berjalan.
- **`jumlahKos`** (`int`): Penanda jumlah data kos yang saat ini tersimpan (bernilai awal `5` dari data contoh dan bertambah setiap kali pengguna menambah data baru).
- **`pilihan`** (`int`): Menyimpan angka menu (`0–4`) yang dipilih pengguna pada menu utama.

## G. Pembagian Fungsi
Program dipecah menjadi 8 fungsi modular agar setiap bagian memiliki tanggung jawab yang jelas, kode lebih mudah dibaca, serta memudahkan proses pengujian dan pemeliharaan:

| Nama Fungsi | Tipe Kembalian | Parameter | Tugas / Kegunaan |
| :--- | :--- | :--- | :--- |
| `main()` | `int` | - | Pusat kendali program yang menampilkan menu utama, memvalidasi pilihan menu pengguna, dan mengarahkan eksekusi ke fungsi fitur yang dipilih. |
| `bersihkanBuffer()` | `void` | - | Mengosongkan sisa karakter yang tertinggal di *input buffer* (`stdin`), seperti karakter *Enter* (`\n`) atau karakter salah ketik, agar tidak mengganggu input berikutnya. |
| `hitungSkor()` | `float` | `int harga, float jarak, int fasilitas` | Menghitung nilai rekomendasi kos pada rentang 0–100 berdasarkan bobot 40% harga, 30% jarak, dan 30% fasilitas. |
| `isiDataContoh()` | `void` | `Kos data[], int *n` | Mengisi 5 data kos contoh secara otomatis saat program dimulai dan menghitung skor awal masing-masing kos. |
| `tampilkanKos()` | `void` | `Kos data[], int n` | Menampilkan seluruh data kos dalam bentuk tabel, sekaligus menghitung rata-rata harga dan menentukan kos dengan skor rekomendasi tertinggi. |
| `tambahKos()` | `void` | `Kos data[], int *n` | Menerima dan memvalidasi input data kos baru dari pengguna, menghitung skor rekomendasinya, lalu menyimpannya ke dalam array. |
| `urutkanKos()` | `void` | `Kos data[], int n` | Mengurutkan seluruh data kos dari skor tertinggi ke terendah (*descending*) menggunakan algoritma *Bubble Sort*, kemudian menampilkan tabel hasilnya. |
| `cariKos()` | `void` | `Kos data[], int n` | Mencari data kos berdasarkan kata kunci nama menggunakan algoritma *Linear Search* dan menampilkan seluruh data yang cocok. |

## H. Penjelasan Pemilihan Algoritma Sorting dan Searching

### 1. Pemilihan Algoritma Sorting: *Bubble Sort* (`urutkanKos`)
- **Cara Kerja:** Membandingkan dua data kos yang bersebelahan (`data[j].skor < data[j + 1].skor`) secara berulang dan menukar posisinya hingga seluruh daftar terurut dari skor tertinggi ke terendah (*descending*).
- **Alasan Pemilihan:**
  - **Optimal untuk Skala Data Kecil:** Kapasitas maksimal data pada sistem dibatasi sebanyak 25 data (`MAX_KOS = 25`). Pada ukuran data kecil, kompleksitas waktu $O(n^2)$ milik *Bubble Sort* tetap berjalan sangat cepat dan instan.
  - **Implementasi Sederhana & Hemat Memori:** *Bubble Sort* bekerja secara *in-place* (kompleksitas ruang $O(1)$) sehingga tidak membutuhkan array tambahan yang besar, serta mudah diterapkan untuk menukar objek `struct Kos` secara utuh tanpa risiko data tertukar antar-atribut.

### 2. Pemilihan Algoritma Searching: *Linear Search* (`cariKos`)
- **Cara Kerja:** Memeriksa elemen array satu per satu secara berurutan mulai dari indeks `0` hingga `n - 1`, lalu mengecek kecocokan kata kunci terhadap atribut `nama` menggunakan fungsi `strstr()`.
- **Alasan Pemilihan:**
  - **Tidak Mewajibkan Data Terurut:** Berbeda dengan *Binary Search* yang mengharuskan data diurutkan berdasarkan nama terlebih dahulu sebelum dicari, *Linear Search* dapat langsung dijalankan kapan saja meskipun data belum diurutkan atau sedang terurut berdasarkan skor.
  - **Mendukung Pencarian Substring (Kata Kunci Sebagian):** Kombinasi *Linear Search* dan `strstr()` memungkinkan pengguna mencari kos cukup dengan mengetikkan sebagian kata (misalnya `"Melati"` atau `"Jaya"`) dan menampilkan semua hasil yang mengandung kata tersebut, bukan hanya satu kecocokan persis.
  - **Ringan untuk Jumlah Data Terbatas:** Dengan maksimal 25 elemen, kompleksitas waktu $O(n)$ sangat ringan dan tidak memerlukan struktur pengindeksan tambahan.