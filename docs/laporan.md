# Laporan Akhir — Sistem Rekomendasi Tempat Kos

## 1. Analisis Masalah & Bukti *Empathize*

### Konteks, Pengguna, dan Kesulitan
Mahasiswa baru maupun mahasiswa perantau yang mencari tempat tinggal di sekitar kampus sering menghadapi kebingungan saat harus memilih satu kos dari banyak alternatif. Informasi harga sewa, jarak ke kampus, kualitas fasilitas, dan ketersediaan kamar biasanya hanya dicatat terpisah tanpa metode perbandingan yang objektif. Akibatnya, calon penyewa sulit menentukan mana kos yang paling seimbang antara harga terjangkau, lokasi dekat, dan fasilitas memadai.

### Bukti Tahap *Empathize*
Berdasarkan pengamatan langsung dan diskusi singkat dengan dua rekan mahasiswa perantau saat mencari kos di awal perkuliahan (identitas dianonimkan), keduanya mengalami kesulitan yang sama ketika membandingkan 5–8 pilihan kos hasil survei. Mereka membutuhkan cara cepat untuk memberi penilaian yang adil sekaligus mengurutkan daftar kos dari yang paling direkomendasikan.

## 2. Solusi dan Batasan

### Solusi yang Dibangun
Program terminal berbahasa C ini membantu mahasiswa menyimpan daftar pilihan kos, menghitung **skor rekomendasi otomatis (0–100)** secara konsisten, menampilkan rekap statistik (rata-rata harga bulanan dan rekomendasi terbaik), serta mengurutkan dan mencari data kos.

### Batasan Program
- Penyimpanan data masih bersifat sementara di memori (*array* maksimal 25 data) dan belum tersimpan ke file eksternal.
- Pencarian nama kos masih *case-sensitive* (peka huruf besar/kecil).
- Pembobotan skor rekomendasi bersifat tetap (40% harga, 30% jarak, 30% fasilitas) dan belum mendukung fitur ubah/hapus data.

## 3. Rancangan Data & Pembagian Fungsi

### Rancangan Data (`struct Kos`)
Setiap entitas kos disimpan dalam `typedef struct Kos` pada *array* `daftarKos[MAX_KOS]` (`MAX_KOS = 25`):
- `nama` (`char[50]`): nama tempat kos.
- `harga` (`int`): harga sewa per bulan dalam Rupiah.
- `jarak` (`float`): jarak ke kampus dalam kilometer.
- `fasilitas` (`int`): penilaian fasilitas pada skala 1–10.
- `skor` (`float`): hasil perhitungan skor rekomendasi otomatis (0–100).

### Pembagian Fungsi (7 Fungsi di Luar `main`)
1. `bersihkanBuffer()` — membersihkan sisa karakter pada `stdin` setelah `scanf()`.
2. `hitungSkor()` — menghitung skor rekomendasi berbobot dari harga, jarak, dan fasilitas.
3. `isiDataContoh()` — mengisi 5 data simulasi awal saat program dimulai.
4. `tampilkanKos()` — menampilkan tabel data kos dan rekap rata-rata harga serta kos terbaik.
5. `tambahKos()` — membaca input data kos baru disertai validasi kapasitas dan rentang nilai.
6. `urutkanKos()` — mengurutkan daftar kos dengan *Bubble Sort* berdasarkan skor tertinggi.
7. `cariKos()` — mencari kos berdasarkan kata kunci nama dengan *Linear Search*.

## 4. Algoritma & Penjelasan Pemilihan

### Pengolahan Data Bermakna (`hitungSkor`)
Program tidak sekadar menyimpan dan menampilkan input, melainkan mengolah data menjadi skor rekomendasi (0–100):
- **Poin Harga (maks. 40)**: `(1.0 - (harga / 2.000.000)) * 40`, dibatasi minimal `0`. Semakin murah harga sewa, semakin tinggi poinnya.
- **Poin Jarak (maks. 30)**: `(1.0 - (jarak / 5.0)) * 30`, dibatasi minimal `0`. Semakin dekat ke kampus, semakin tinggi poinnya.
- **Poin Fasilitas (maks. 30)**: `(fasilitas / 10.0) * 30`. Semakin lengkap fasilitas, semakin tinggi poinnya.

### Pemilihan Algoritma *Sorting* — Bubble Sort
Fungsi `urutkanKos()` mengimplementasikan **Bubble Sort** secara mandiri untuk mengurutkan data berdasarkan **Skor Rekomendasi Tertinggi** (*descending*).

*Alasan pemilihan*: Jumlah data maksimal hanya 25 entri (`MAX_KOS = 25`), sehingga kompleksitas $O(n^2)$ pada Bubble Sort tetap sangat cepat dan tidak membebani memori, sekaligus mudah dipahami alurnya melalui mekanisme perbandingan dan penukaran elemen bersebelahan.

### Pemilihan Algoritma *Searching* — Linear Search
Fungsi `cariKos()` mengimplementasikan **Linear Search** secara mandiri menggunakan `strstr(data[i].nama, kunci) != NULL`.

*Alasan pemilihan*: Data diurutkan berdasarkan skor rekomendasi (bukan berdasarkan abjad nama), dan pengguna sering kali hanya mengetikkan sebagian kata kunci nama kos (*substring*). Linear Search dapat mencari langsung tanpa mensyaratkan data terurut berdasarkan nama terlebih dahulu dan mampu menampilkan seluruh kos yang cocok.
