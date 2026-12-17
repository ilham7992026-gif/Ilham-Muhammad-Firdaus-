# Metode M1 — Klasifikasi (K08)

## Ruang lingkup
M1 menilai aspek klasifikasi pengaduan (simulasi UAS, bukan kebijakan resmi).

## Indikator, bobot, rubrik
Total bobot M1 = 100%.

| Indikator | Bobot | Satuan | Arah | Konversi ke skor 0-100 |
|---|---:|---|---|---|
| Kategori pengaduan | 50% | kategori | CATEGORY | Administrasi=50; Fasilitas=60; Lingkungan=70; Keselamatan=100; Informasi=25. Kategori kosong => `DATA_INCOMPLETE`; tidak dikenal => `INVALID`. |
| Jenis layanan | 30% | kategori (kode unit) | ASSUMPTION | Peta eksplisit: Administrasi-ADM01, Fasilitas-FAS01, Lingkungan-LING01, Keselamatan-KES01, Informasi-INF01. Sesuai=100; mismatch (keduanya dikenal) = 50; kosong => `DATA_INCOMPLETE`; tidak dikenal => `INVALID`. |
| Kesesuaian klasifikasi | 20% | % | BENEFIT | `score = 100*(x-min)/(max-min)`, clamp oleh validasi rentang 0-100. Jika `max==min` => 50. Kosong => `DATA_INCOMPLETE`; luar rentang => `INVALID`. |

## Rumus
`M1 = 0.50*SkorKategori + 0.30*SkorJenisLayanan + 0.20*SkorKesesuaian`

Skor indikator disimpan sebagai `double` (presisi internal). Tampilan memakai 2 desimal.

## Contoh hitung manual
Contoh record (VALID), min kesesuaian=50, max kesesuaian=100:
- Kategori = Keselamatan => 100
- Kode unit = KES01 (sesuai) => 100
- Kesesuaian = 80% => `100*(80-50)/(100-50)=60`

`M1 = 0.50*100 + 0.30*100 + 0.20*60 = 50 + 30 + 12 = 92.00`

Contoh mismatch:
- Kategori Fasilitas (60), kode LING01 (mismatch => 50), kesesuaian 60 pada rentang 50-100 => 20
- `M1 = 0.50*60 + 0.30*50 + 0.20*20 = 30 + 15 + 4 = 49.00`

## Aturan status data
- `DATA_INCOMPLETE`: field wajib kosong/tidak diketahui. Bukan skor 0; record tidak masuk hitung/ranking.
- `INVALID`: kategori/kode di luar peta atau nilai di luar rentang. Tidak masuk hitung/ranking.
- Hanya `VALID` yang dihitung.

## Asumsi & keterbatasan
- Mapping jenis layanan adalah asumsi simulasi yang dapat diedit, bukan struktur organisasi nyata.
- Pengaduan "Keselamatan" adalah simulasi administrasi prioritas, **bukan sistem tanggap darurat**.
- Normalisasi kesesuaian memakai min-max dari record VALID dalam dataset/skenario aktif (30 record).
- Bobot/rubrik berasal dari spesifikasi K08; bukan kebijakan resmi.

## Lokasi implementasi
- Konversi indikator: `src/m1.hpp`, `src/m1.cpp` (`konversiKategoriPengaduan`, `konversiJenisLayanan`, `konversiKesesuaianKlasifikasi`, `hitungM1`).
- Integrasi hitung: `src/algorithms.cpp` (`calculateScores` memanggil fungsi M1).
- Uji: `src/selftest_m1.cpp`.
