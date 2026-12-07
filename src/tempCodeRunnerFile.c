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