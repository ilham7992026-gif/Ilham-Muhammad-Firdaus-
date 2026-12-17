# Data Dictionary — Dataset Sintetis K08

## 1. Identitas dataset
- File: `data/dataset_synthetic.csv`
- Studi kasus: K08 Pengelolaan Pengaduan dan Layanan Publik
- `data_origin`: `SYNTHETIC` (semua baris)
- `seed`: `42` (default, direkam per baris)
- Jumlah record: **tepat 30** (1 header + 30 baris data)
- Generator: `tools/generate_data.cpp` (C++17, `<random>`, `<vector>`, `<fstream>`, `<iomanip>`, `<string>`)
- Perintah:
  - `g++ -std=c++17 -Wall -Wextra -pedantic tools/generate_data.cpp -o /tmp/generate_data`
  - `/tmp/generate_data`
- Reproduksibilitas: seed sama (42) + algoritma sama => dataset yang dihasilkan konsisten (generator deterministik untuk seed tetap).

## 2. Definisi kolom
| Kolom | Tipe | Satuan/format | Rentang/nilai sah | Kosong? | Deskripsi |
|---|---|---|---|---|---|
| `id` | int | ID | 1..30, unik | Tidak | ID pengaduan unik |
| `nama_pelapor` | string | teks | `Pelapor_1`..`Pelapor_30` | Tidak | Nama pelapor fiktif (bukan orang nyata) |
| `kategori` | string (kategori) | kategori | Administrasi, Fasilitas, Lingkungan, Keselamatan, Informasi | Tidak | Kategori pengaduan (M1) |
| `kode_unit` | string (kode) | kode | ADM01, FAS01, LING01, KES01, INF01 | Tidak | Kode unit layanan (M1, ASSUMPTION mapping) |
| `kesesuaian_persen` | double | % | 0.00..100.00 | Tidak (di dataset utama) | Persentase kesesuaian klasifikasi (M1, BENEFIT) |
| `tingkat_keparahan` | int | level 0-4 | 0,1,2,3,4 | Tidak (di dataset utama) | Tingkat keparahan (M2, URGENCY) |
| `dampak_masyarakat` | int | jumlah orang | 0..500 | Tidak (di dataset utama) | Estimasi jumlah terdampak (M2, URGENCY) |
| `urgensi_penanganan` | int | level 0-4 | 0,1,2,3,4 | Tidak (di dataset utama) | Urgensi penanganan (M2, URGENCY) |
| `status_data` | string (enum) | status | `VALID`, `DATA_INCOMPLETE`, `INVALID` | Tidak | Status kualitas record |
| `data_origin` | string | label | `SYNTHETIC` | Tidak | Penanda data sintetis |
| `seed` | int | angka | 42 | Tidak | Seed generator |

## 3. Mapping kategori -> kode unit (ASSUMPTION simulasi)
Mapping eksplisit (dapat diedit sebelum/dalam generator; bukan nilai intrinsik unit layanan):

| Kategori | Kode unit (sesuai) | Nama unit simulasi | Skor jenis layanan jika sesuai | Jika mismatch (unit valid lain) |
|---|---|---|---:|---:|
| Administrasi | ADM01 | Layanan Administrasi | 100 | 50 |
| Fasilitas | FAS01 | Layanan Fasilitas | 100 | 50 |
| Lingkungan | LING01 | Layanan Lingkungan | 100 | 50 |
| Keselamatan | KES01 | Layanan Keselamatan (simulasi admin) | 100 | 50 |
| Informasi | INF01 | Layanan Informasi | 100 | 50 |

Kode/kategori di luar tabel => `INVALID`. Field kosong/tidak diketahui => `DATA_INCOMPLETE`.

## 4. Distribusi & hubungan yang dibangun (simulasi)
- Kategori dipilih dengan distribusi bobot diskrit (Fasilitas sedikit lebih sering, Informasi sedikit lebih jarang) + slot cakupan terencana untuk memastikan semua kategori hadir.
- **Keparahan** dipengaruhi oleh baseline kategori (Keselamatan cenderung lebih tinggi, Informasi lebih rendah) + noise kecil integer.
- **Urgensi** dikorelasikan dengan keparahan (dimulai dari keparahan + noise, lalu didorong naik bila jauh di bawah keparahan) — tidak independen.
- **Dampak masyarakat** dikorelasikan dengan kategori dan keparahan (baseline kategori + faktor keparahan + noise) — nilai lebih besar untuk skenario keselamatan/lingkungan berat.
- **Kesesuaian klasifikasi** lebih tinggi saat kode unit sesuai kategori (sekitar 70-100) dan cenderung lebih rendah saat mismatch (sekitar 50-70) + noise.
- 4 record mismatch sengaja dimasukkan (kode unit valid tapi tidak sesuai kategori) untuk menguji indikator "Jenis layanan" (skor 50) dan variasi M1.
- Beberapa anchor/boundary dipertahankan (dampak 0, kesesuaian 100, level 0/4) untuk uji batas.
- Hubungan ini adalah pola probabilistik simulasi; **bukan kausalitas empiris**.

## 5. Cakupan pengujian yang disediakan data
- Semua 5 kategori hadir (Administrasi/Fasilitas/Lingkungan/Keselamatan/Informasi).
- Semua 30 record `VALID` (dataset utama bersih).
- Ada mismatch kategori-kode unit (4 record) untuk uji rubrik jenis layanan.
- Ada boundary: keparahan 0 & 4, urgensi 0 & 4, dampak 0, kesesuaian 100.
- Nilai dalam rentang; tidak ada ID duplikat; tidak ada nilai negatif tidak sah.

## 6. Catatan status data (untuk tahap selanjutnya)
- `DATA_INCOMPLETE`: field wajib kosong/tidak diketahui (bukan skor 0); tidak masuk hitung/ranking.
- `INVALID`: nilai di luar rentang/kategori-kode tak dikenal; tidak masuk hitung/ranking.
- Dataset utama 30 record ini semua `VALID`. Fixture incomplete/invalid akan dibuat terpisah saat tahap pengujian (Prompt 10/11) agar tidak mencemari dataset utama.

## 7. Asumsi & keterbatasan
- Data sepenuhnya fiktif/sintetis; tidak merepresentasikan pengaduan nyata.
- Mapping jenis layanan adalah asumsi simulasi, bukan struktur organisasi nyata.
- Pengaduan "Keselamatan" hanya simulasi administrasi prioritas; **bukan sistem tanggap darurat**.
- Distribusi/relasi adalah skenario uji, bukan bukti empiris.
- Normalisasi min-max (untuk kesesuaian & dampak) dihitung atas 30 record dalam satu dataset/skenario yang sama saat runtime aplikasi.
