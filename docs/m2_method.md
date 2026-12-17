# Metode M2 — Prioritas (K08)

## Ruang lingkup
M2 menilai prioritas penanganan pengaduan (simulasi UAS, bukan kebijakan resmi/sistem tanggap darurat).

## Indikator, bobot, rubrik
Total bobot M2 = 100%.

| Indikator | Bobot | Satuan | Arah | Sumber/rumus konversi |
|---|---:|---|---|---|
| Tingkat keparahan | 40% | level 0-4 | URGENCY (ordinal) | Level 0-4 = 0,25,50,75,100. Kosong => `DATA_INCOMPLETE`; luar rentang => `INVALID`. |
| Dampak terhadap masyarakat | 35% | jumlah terdampak (orang) | URGENCY (BENEFIT) | `score = 100*(x-min)/(max-min)`, `x=dampak_masyarakat`. Jika `max==min` => 50. Kosong => `DATA_INCOMPLETE`; negatif => `INVALID`. |
| Urgensi penanganan | 25% | level 0-4 | URGENCY (ordinal) | Level 0-4 = 0,25,50,75,100. Kosong => `DATA_INCOMPLETE`; luar rentang => `INVALID`. |

## Rumus
`M2 = 0.40*SkorKeparahan + 0.35*SkorDampak + 0.25*SkorUrgensi`

Skor indikator disimpan sebagai `double` (presisi internal). Tampilan memakai 2 desimal.

## Contoh hitung manual
Contoh (VALID), min dampak=0, max dampak=220:
- Keparahan = 4 => 100
- Dampak = 110 => `100*(110-0)/(220-0)=50`
- Urgensi = 3 => 75

`M2 = 0.40*100 + 0.35*50 + 0.25*75 = 40 + 17.5 + 18.75 = 76.25`

## Aturan status data
- `DATA_INCOMPLETE`: field wajib kosong/tidak diketahui. Bukan skor 0; record tidak masuk hitung/ranking.
- `INVALID`: nilai di luar rentang (level bukan 0-4, dampak negatif). Tidak masuk hitung/ranking.
- Hanya `VALID` yang dihitung.

## Asumsi & keterbatasan
- "Jumlah terdampak" adalah nilai simulasi pada dataset sintetis.
- Pengaduan keselamatan adalah simulasi administrasi prioritas, **bukan sistem tanggap darurat**.
- Normalisasi dampak memakai min-max record VALID dalam dataset/skenario aktif (30 record).
- Bobot/rubrik berasal dari spesifikasi K08; bukan kebijakan resmi/bukti empiris.

## Lokasi implementasi
- Konversi indikator: `src/m2.hpp`, `src/m2.cpp` (`konversiTingkatKeparahan`, `konversiDampakMasyarakat`, `konversiUrgensiPenanganan`, `hitungM2`).
- Integrasi hitung: `src/algorithms.cpp` (`calculateScores` memanggil fungsi M2).
- Uji: `src/selftest_m2.cpp`.
