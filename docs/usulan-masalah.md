# Usulan Masalah — Sistem Rekomendasi Tempat Kos

1. Konteks dan Pengguna
Masalah ini terjadi di lingkungan sekitar tempat kerja atau kampus, khususnya mahasiswa baru atau mahasiswa perantau
yang mencari tempat tinggal kos untuk masa perkuliahan. Calon pengguna utama program ini adalah seseorang yang sedang mencari kos atau mahasiswa yang sedang membandingkan beberapa alternatif kos sebelum menentukan pilihan.

2. Masalah dan Cara Penanganan Saat Ini
Saat mencari kos, mahasiswa biasanya mengumpulkan informasi dari berbagai sumber yaitu (brosur, survei langsung, atau grup obrolan) 
lalu mencatatnya di catatan ponsel atau hanya mengandalkan ingatan. Kesulitan ini muncul ketika harus membandingkan banyak pilihan sekaligus berdasarkan beberapa kriteria yang saling bikin perbandingan: harga sewa bulanan, jarak ke kampus, dan kelengkapan fasilitas. Tanpa perhitungan yang konsisten, keputusan sering kali terasa subjektif dan memakan waktu lama.

3. Rencana Pendataan
Dalam proyek ini saya berencana untuk mengumpulkan datanya menanyakan ke teman teman Mahasiswa UPI Purwakarta yang sekarang ini sedang menenpati kos dan ingin membandingkan kos mana yang lebih bagus dan terbaik.

4. Solusi dan Manfaat
Program berbasis terminal berbahasa C ini membantu pengguna mencatat daftar pilihan kos ke dalam satu tempat terstruktur, 
dan menghitung skor rekomendasi otomatis (0–100) secara objektif berdasarkan bobot: harga (40%), jarak ke kampus (30%), dan skor fasilitas (30%), serta menyajikan rekap statistik berupa rata-rata harga kos dan rekomendasi terbaik.

5. Batasan Proyek
- Data disimpan sementara di memori (array) selama program berjalan (belum menggunakan penyimpanan file/basis data permanen).
- Kapasitas data masih dibatasi maksimal 25 entri kos.
- Kriteria penilaian menggunakan bobot tetap yang belum dinamis (40% harga, 30% jarak, 30% fasilitas) dan belum mendukung fitur edit/hapus data.

6. Rencana Data, *Sorting*, dan *Searching*
- Rencana Data (`struct Kos`)**: `nama`, `harga`, `jarak`, `fasilitas`, dan `skor` (kapasitas `MAX_KOS = 25`, dengan 5 data simulasi awal).
- Rencana *Sorting***: Mengurutkan daftar kos dengan **Bubble Sort** berdasarkan Skor Rekomendasi Tertinggi (*descending*).
- Rencana *Searching***: Mencari kos berdasarkan nama menggunakan **Linear Search** (*substring match*) agar pengguna dapat langsung menemukan detail kos tertentu dari daftar.

