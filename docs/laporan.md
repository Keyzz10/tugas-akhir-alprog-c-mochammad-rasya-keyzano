## A. Analisis Masalah
Mahasiswa, terutama mahasiswa baru atau perantau, sering mengalami kesulitan saat memilih tempat kos di sekitar kampus. Pilihan kos cukup banyak, tetapi masing-masing memiliki kelebihan dan kekurangan yang berbeda, seperti harga murah tetapi jaraknya jauh, lokasi dekat tetapi fasilitasnya minim, atau fasilitas lengkap tetapi harganya mahal.

Selama ini perbandingan kos masih dilakukan secara manual dengan mencatat di kertas, catatan ponsel, atau sekadar mengingatnya. Cara tersebut membuat penilaian menjadi kurang objektif, memakan waktu, dan rawan salah pilih. Oleh karena itu, dibutuhkan program sederhana yang dapat menyimpan data kos, menghitung skor rekomendasi secara otomatis berdasarkan harga, jarak, dan fasilitas, serta mempermudah pencarian dan pengurutan pilihan kos terbaik.

## B. Bukti Empathize
Pengguna sistem ini adalah seorang mahasiswa atau seseorang yang sedang mencari kos dekat temat dia bekerja,bersekolah atau kuliah. Sistem ini hadir untuk membantu menyelesaikan permasalahan tersebut, jadi untuk mencoba sistem ini saya menanyakan ke teman teman terdekat saya dia kos dimana dan apa fasilitas yang didapat serta berapa harganya kos tersebut, dan nanti hasilnya akan muncul manakah kost yang terbaik dari segi harga,kualitas, dan fasilitas.

## C. Solusi dan Batasan
Solusi yang dibuat adalah program berbahasa C berbasis terminal (CLI) untuk mencatat data kos, menghitung skor rekomendasi otomatis, serta menampilkan perbandingan daftar kos. Sistem menghitung skor rekomendasi dalam rentang 0 sampai 100 dengan pembobotan 40% harga (batas acuan Rp2.000.000/bulan), 30% jarak ke kampus (batas acuan 5 km), dan 30% kelengkapan fasilitas (skala 1 sampai 10).

Fitur yang tersedia pada program ini:
- Menampilkan seluruh daftar kos beserta rata-rata harga dan rekomendasi terbaik.
- Menambahkan data kos baru lengkap dengan validasi input.
- Menghitung skor rekomendasi setiap kos secara otomatis.
- Mengurutkan daftar kos dari skor tertinggi ke terendah.
- Mencari data kos berdasarkan kata kunci nama.

## D. Batasan Program
Program berjalan pada terminal tanpa antarmuka grafis (GUI), internet, maupun basis data. Kapasitas penyimpanan dibatasi maksimum 25 data kos (`MAX_KOS = 25`). Data hanya tersimpan sementara di memori (RAM) sehingga akan hilang ketika program ditutup. Program belum menyediakan fitur ubah data (edit), hapus data (delete), maupun login pengguna. Selain itu, pencarian nama kos masih membedakan huruf besar dan huruf kecil (case-sensitive).

## E. Alur Utama Program
Alur utama program adalah sebagai berikut:

Program menyiapkan array `daftarKos` berkapasitas 25, variabel `jumlahKos = 0`, lalu mengisi 5 data contoh awal melalui fungsi `isiDataContoh()`. Menu utama ditampilkan di dalam perulangan `do-while`, kemudian pengguna memasukkan angka pilihan menu. Program menjalankan fungsi yang sesuai menggunakan `switch`. Jika input bukan angka atau berada di luar pilihan 0 sampai 4, program menampilkan pesan kesalahan dan membersihkan sisa input menggunakan `bersihkanBuffer()`. Setelah satu fitur selesai dijalankan, program memeriksa apakah pilihan tidak sama dengan 0 untuk menampilkan menu kembali, dan berhenti saat pengguna memilih 0.

Alur pada fitur utama program:
- Tambah data: memeriksa apakah kapasitas masih tersedia, membaca input nama, harga, jarak, dan fasilitas dengan validasi perulangan `do-while`, menghitung skor lewat `hitungSkor()`, lalu menyimpannya ke `daftarKos[jumlahKos]` dan menambah nilai `jumlahKos`.
- Tampilkan data: mencetak seluruh isi array dalam bentuk tabel rapi sambil menjumlahkan harga untuk menghitung rata-rata serta mencari indeks kos dengan skor tertinggi.
- Urut dan cari: dijelaskan pada bagian pemilihan algoritma.

## F. Rancangan Data
Program menggunakan satu `struct` utama yang disimpan di dalam array.

```c
typedef struct {
  char nama[50];
  int harga;    
  float jarak;   
  int fasilitas; 
  float skor;   
} Kos;
```

Struktur data tersebut digunakan untuk menyimpan:
- Nama kos (maksimal 49 karakter dan mendukung spasi).
- Harga sewa kos per bulan dalam satuan rupiah.
- Jarak lokasi kos ke kampus dalam satuan kilometer.
- Skor fasilitas pada rentang 1 sampai 10.
- Skor rekomendasi hasil perhitungan otomatis pada rentang 0 sampai 100.

Seluruh data disimpan dalam array `Kos daftarKos[MAX_KOS]` dengan `MAX_KOS = 25`. Variabel `jumlahKos` mencatat banyaknya data yang sudah terisi, dan pada awal program langsung terisi 5 data contoh untuk memudahkan pengujian.

## G. Pembagian Fungsi

| Fungsi | Kegunaan |
| :--- | :--- |
| `bersihkanBuffer()` | Membersihkan sisa karakter (seperti tombol Enter atau salah ketik huruf) di input buffer agar tidak mengganggu input berikutnya. |
| `hitungSkor()` | Menghitung skor rekomendasi (0–100) berdasarkan bobot 40% harga, 30% jarak, dan 30% fasilitas. |
| `isiDataContoh()` | Mengisi 5 data kos contoh saat program pertama kali dijalankan beserta skor awalnya. |
| `tampilkanKos()` | Menampilkan seluruh data kos dalam bentuk tabel, rata-rata harga, dan rekomendasi kos terbaik. |
| `tambahKos()` | Membaca dan memvalidasi input data kos baru dari pengguna lalu menyimpannya ke dalam array. |
| `urutkanKos()` | Mengurutkan data kos dari skor tertinggi ke terendah dan menampilkan hasilnya. |
| `cariKos()` | Mencari data kos berdasarkan kata kunci nama yang dimasukkan pengguna. |
| `main()` | Menampilkan menu utama dan mengatur alur pemilihan fitur program. |

## H. Pemilihan Algoritma Searching
Fitur pencarian terdapat pada fungsi `cariKos()` dan menggunakan algoritma Linear Search (Sequential Search). Program memeriksa data kos satu per satu secara berurutan dari indeks pertama (`0`) sampai indeks terakhir (`n - 1`). Pada setiap elemen, fungsi `strstr()` digunakan untuk mengecek apakah kata kunci yang diketik pengguna terdapat di dalam atribut `nama`.

Sebagai contoh, data bernama `Kos Melati` dapat ditemukan dengan kata kunci:
- `Kos Melati`
- `Melati`
- `Kos`

Algoritma ini dipilih karena data di dalam array tidak selalu terurut berdasarkan nama, sehingga Binary Search tidak dapat langsung digunakan tanpa pengurutan nama terlebih dahulu. Selain itu, Linear Search yang digabungkan dengan `strstr()` mendukung pencarian potongan kata, mudah diimplementasikan, dan cukup cepat untuk kapasitas maksimal 25 data.

## I. Pemilihan Algoritma Sorting
Fitur pengurutan terdapat pada fungsi `urutkanKos()` dan menggunakan algoritma Bubble Sort untuk mengurutkan data dari skor rekomendasi tertinggi ke terendah (descending).

Proses pengurutan dilakukan dengan membandingkan dua data yang bersebelahan pada indeks `j` dan `j + 1`. Jika `data[j].skor < data[j + 1].skor`, posisi kedua data tersebut ditukar menggunakan variabel sementara `Kos temp`. Proses ini diulang hingga seluruh elemen berada pada urutan yang benar, lalu langsung ditampilkan melalui `tampilkanKos()`.

Bubble Sort dipilih karena:
- Alurnya sederhana dan mudah dijelaskan langkah demi langkah.
- Pertukaran elemen `struct Kos` dapat dilakukan secara utuh dalam satu kali penukaran tanpa khawatir data antar-atribut tertukar.
- Performanya sangat memadai karena jumlah maksimal data hanya 25 elemen.

## J. Pengujian
Pengujian dilakukan di terminal dengan menggunakan 5 data contoh awal serta penambahan data baru. Pengujian mencakup beberapa kasus, yaitu menjalankan alur menu normal, menampilkan daftar kos dan rekap, menambah data kos baru, menguji validasi saat pengguna salah memasukkan huruf atau angka di luar batas, mengurutkan data berdasarkan skor tertinggi, mencari nama kos yang ditemukan maupun tidak ditemukan, hingga keluar dari program. Seluruh hasil pengujian berjalan sesuai harapan.

Untuk hasil pengujian lebih detail dapat dilihat pada [pengujian.md](pengujian.md).

## K. Kesimpulan
Program Sistem Rekomendasi Kos berhasil menyediakan solusi sederhana berbasis terminal untuk membantu mahasiswa membandingkan dan menentukan pilihan kos secara lebih objektif. Program mampu menyimpan data kos, menghitung skor rekomendasi otomatis, menampilkan rekap rata-rata harga serta kos terbaik, mengurutkan data berdasarkan skor tertinggi, dan mencari kos berdasarkan nama.

Program ini masih memiliki beberapa keterbatasan, yaitu data belum tersimpan ke dalam file eksternal sehingga hilang saat program ditutup, pencarian nama masih sensitif terhadap huruf besar dan kecil, serta belum tersedia fitur ubah dan hapus data. Untuk pengembangan berikutnya, program dapat ditambahkan fitur penyimpanan ke file (`.txt` atau `.csv`), pencarian yang tidak membedakan huruf kapital, serta fitur edit dan hapus data kos.