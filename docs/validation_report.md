# Laporan Validasi, Statistik, dan Sensitivitas — Tahap 11 (K08)

## Ruang lingkup & metode
- Sumber data: `data/dataset_synthetic.csv` (tepat 30 record, fiktif, `data_origin=SYNTHETIC`, `seed=42`).
- Validator: program C++17 sementara `/tmp/k08_validator.cpp` (dikompilasi dengan `g++ -std=c++17 -Wall -Wextra -pedantic -I. ...`, sumber proyek `src/io_utils,m1,m2,algorithms,linked_list`). Hasil aktual dari eksekusi `/tmp/k08_validator` (EXIT 0).
- Baseline rumus (TIDAK diubah): `S = 0.50*M1 + 0.50*M2`, bobot indikator M1 50/30/20, M2 40/35/25.
- Batasan: ini validasi/karakteristik data sintetis untuk simulasi UAS; **bukan** validitas empiris, bukan fairness, bukan diagnosis, bukan standar profesional/kebijakan resmi, bukan sistem tanggap darurat.

## 1) Hasil validasi data
| Pemeriksaan | Hasil aktual | Status |
|---|---|---|
| Load CSV (header+parse) | ok=1, totalRows=30, loaded=30, skipped=0, count=30 | PASS |
| Jumlah record tepat 30 | 30 | PASS |
| ID unik 1..30 | unique_ids=30, bad_range_count=0 | PASS |
| Rentang nilai | kesesuaian 0-100, keparahan 0-4, urgensi 0-4, dampak >=0 | PASS |
| Kategori/kode/status/origin/seed | 5 kategori hadir; status VALID semua; SYNTHETIC; seed 42 | PASS |
| Duplikat ID | tidak ada (load+set) | PASS |

Frekuensi kategori: Administrasi 5, Fasilitas 7, Informasi 4, Keselamatan 6, Lingkungan 8. Status: VALID 30. Unit: ADM01 4, FAS01 7, INF01 4, KES01 7, LING01 8 (termasuk 4 mismatch yang disengaja).

## 2) Statistik deskriptif (aktual)
| Variabel | n | Min | Max | Mean | Median |
|---|---:|---:|---:|---:|---:|
| kesesuaian_persen (%) | 30 | 50.00 | 100.00 | 78.93 | 81.00 |
| dampak_masyarakat (orang) | 30 | 0.00 | 220.00 | 79.53 | 60.00 |
| tingkat_keparahan (0-4) | 30 | 0.00 | 4.00 | 1.93 | 2.00 |
| urgensi_penanganan (0-4) | 30 | 0.00 | 4.00 | 2.13 | 2.00 |
| Skor M1 | 30 | 27.50 | 96.40 | 70.66 | 72.40 |
| Skor M2 | 30 | 0.48 | 100.00 | 45.32 | 42.05 |
| Skor akhir S | 30 | 13.99 | 98.20 | 57.99 | 55.77 |

## 3) Hubungan variabel (karakteristik data sintetis, BUKAN bukti empiris/kausal)
- Mismatch kategori-unit (ASSUMPTION): 4 record; semua mismatch memiliki kesesuaian <=70 (4/4), sedangkan 24 record match memiliki kesesuaian >=70. (konsisten dengan aturan generator: match cenderung tinggi, mismatch cenderung lebih rendah.)
- Keparahan/urgensi rata-rata kategori Keselamatan (3.33/3.50) lebih tinggi dari rata-rata keseluruhan (1.93/2.13).
- Dampak rata-rata Keselamatan (186.67) jauh lebih tinggi dari Informasi (6.00).
- Interpretasi: pola ini **sengaja dibangun** oleh generator untuk uji variasi/prioritas; **bukan kausalitas/temuan empiris**.

## 4) Normalisasi, max==min, pembagian nol, outlier, satuan
- Cek dataset aktual: max==min kesesuaian? NO; max==min dampak? NO.
- Simulasi max==min (fungsi konversi): `konversiKesesuaianKlasifikasi(80,80,80,true)=50.00`, `konversiDampakMasyarakat(50,50,50,true)=50.00` (sesuai aturan; **tanpa pembagian nol**).
- Outlier dampak (IQR): Q1=19.75, Q3=117.50, IQR=97.75, fences [-126.88, 264.12] -> outlier: (none). Nilai 220 berada dalam fence (nilai tinggi tapi masih dalam rentang desain 0-500).
- Satuan/konsistensi: persentase 0-100, level 0-4, jumlah orang >=0; tidak ada ketidaksesuaian unit terdeteksi.

## 5) Sensitivitas bobot (WHAT-IF, terpisah; baseline TIDAK diubah)
Baseline tetap `0.50*M1 + 0.50*M2`.

| Skenario | Bobot (M1,M2) | Top1 | Rank berubah | Max perpindahan | Top3 (ID, S) |
|---|---:|---|---:|---:|---|
| baseline | 0.50,0.50 | ID26 | 0/30 | 0 | ID26(98.20), ID5(98.00), ID12(92.88) |
| lebih_M1 | 0.60,0.40 | ID26 | 12/30 | 3 (ID13) | ID26(97.84), ID5(97.60), ID12(93.35) |
| lebih_M2 | 0.40,0.60 | ID26 | 11/30 | 2 (ID13) | ID26(98.56), ID5(98.40), ID12(92.42) |
| M1_dominan | 0.70,0.30 | ID26 | 19/30 | 6 (ID13) | ID26(97.48), ID5(97.20), ID12(93.81) |
| M2_dominan | 0.30,0.70 | ID26 | 18/30 | 3 (ID13) | ID26(98.92), ID5(98.80), ID12(91.96) |

Temuan: Top 3 stabil (ID26, ID5, ID12) di semua skenario; perubahan rank terjadi pada record tengah (maks pindah 6 pada ID13 saat M1 dominan). Ini menunjukkan sensitivitas moderat pada bagian tengah, tetapi tidak mengubah prioritas teratas. **Ini skenario what-if simulasi, bukan rekomendasi bobot kebijakan.**

## 6) Keterbatasan
- Data sintetis 30 record, seed 42; distribusi/relasi adalah desain generator, bukan sampel populasi nyata.
- Normalisasi min-max bergantung pada komposisi dataset aktif (skor dapat berubah jika dataset berubah).
- Mapping jenis layanan adalah asumsi eksplisit; kategori "Keselamatan" hanya simulasi administrasi.
- Tidak ada uji statistik inferensial/klaim signifikansi; tidak ada validasi eksternal.

## 7) Rekomendasi (teknis, non-kebijakan)
- Pertahankan baseline bobot spesifikasi K08; gunakan skenario what-if hanya sebagai lampiran analisis.
- Jika dataset diganti, jalankan ulang validator + pengujian karena min/max normalisasi berubah.
- Untuk tahap 12, tampilkan disclaimer "data sintetis/simulasi UAS" pada demo/laporan.

## Perintah bukti
- `g++ -std=c++17 -Wall -Wextra -pedantic -I. /tmp/k08_validator.cpp src/linked_list.cpp src/io_utils.cpp src/m1.cpp src/m2.cpp src/algorithms.cpp -o /tmp/k08_validator` -> EXIT 0.
- `/tmp/k08_validator` -> EXIT 0, output memuat "VALIDATOR_DONE".
