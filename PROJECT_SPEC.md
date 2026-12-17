# PROJECT_SPEC.md — K08 Pengelolaan Pengaduan dan Layanan Publik

## 1. Identitas kasus
- Kelompok: **K08**
- Studi kasus: **Pengelolaan Pengaduan dan Layanan Publik**
- Modul: **M1-Klasifikasi** dan **M2-Prioritas**
- Formula skor akhir: **`S = 0.50*M1 + 0.50*M2`**
- Sumber spesifikasi tahap ini: `01_analisis_spesifikasi.md` (K08). Dokumen sumber pembagian kelompok/workbook data dictionary **tidak ditemukan** di workspace saat tahap 01; bila tersedia nanti, spesifikasi harus dicocokkan ulang tanpa mengubah bobot.

## 2. Masalah
Pengaduan publik datang dengan kategori, tingkat keparahan, dampak, dan urgensi yang beragam. Tanpa pengelolaan terstruktur, klasifikasi dan prioritas penanganan sulit dilakukan secara konsisten. Aplikasi ini mensimulasikan pengelolaan 30 pengaduan fiktif untuk membantu klasifikasi dan penentuan prioritas secara transparan.

## 3. Tujuan
- Mengelola 30 data pengaduan sintetis secara terstruktur.
- Menghitung skor M1 (klasifikasi) dan M2 (prioritas) sesuai bobot/rubrik.
- Menghasilkan skor akhir `S` dan ranking pengaduan VALID.
- Mendemonstrasikan 6 materi algoritma RPS dalam satu aplikasi C++17 console.

## 4. Aktor
- **Operator/Admin simulasi (pengguna console):** input/kelola data, jalankan hitung, cari, urutkan, lihat ranking, undo via stack, simpan/muat.
- **Dosen/penguji:** menjalankan program/web demo dan memeriksa bukti.

## 5. Ruang lingkup
### Fitur inti
- Load/generate dataset sintetis 30 record (seed 42, reproducible).
- Tampilkan daftar pengaduan (dari linked list).
- CRUD record pengaduan (tambah/ubah/hapus) dengan validasi status.
- Hitung skor M1, M2, S untuk record VALID.
- Sorting manual ranking (mis. Selection Sort, descending S).
- Searching manual berdasarkan ID/kata kunci (mis. Linear Search).
- Stack LIFO manual untuk riwayat aksi/undo.
- Simpan/muat data ke file teks (file handling) untuk persistensi sederhana.
- Laporan ringkas/ranking.

### Non-fitur
- Bukan sistem pengaduan publik nyata/produksi.
- Bukan sistem tanggap darurat; pengaduan keselamatan hanya simulasi administrasi.
- Tidak ada database/server/auth nyata, tidak ada integrasi API berbayar.
- Tidak ada klaim kebijakan resmi atau bukti empiris.
- Python tidak dipakai sebagai implementasi utama.

## 6. Kebutuhan fungsional (ringkas)
- FR1: Sistem menyediakan 30 record sintetis awal dengan seed 42.
- FR2: Sistem menampilkan semua record beserta status `VALID/DATA_INCOMPLETE/INVALID`.
- FR3: Sistem memvalidasi field; record non-VALID tidak masuk hitung/ranking.
- FR4: Sistem menghitung M1, M2, S sesuai formula/bobot.
- FR5: Sistem mencari record secara manual (linear search).
- FR6: Sistem mengurutkan ranking secara manual (selection sort).
- FR7: Sistem mendukung undo aksi tertentu via stack LIFO manual.
- FR8: Sistem menyimpan/memuat data ke file.

## 7. Kebutuhan nonfungsional
- Dapat dikompilasi dengan `g++ -std=c++17` di Codespaces.
- Berjalan via console/menu teks; modular (fungsi/file terpisah).
- Deterministik untuk seed sama.
- Tidak menyimpan secret/data pribadi.
- Output skor ditampilkan 2 desimal; presisi internal dipertahankan.

## 8. Input — Proses — Output
| Input | Proses | Output |
|---|---|---|
| Dataset 30 record (generate/load file) | Validasi field & status | Daftar record + status |
| Pilihan menu user | CRUD via linked list + pointer | Data terbarui |
| Record VALID | Konversi indikator ke skor 0–100, hitung M1/M2/S | Skor per record (2 desimal) |
| Kumpulan skor VALID | Selection sort descending S | Ranking prioritas |
| ID/kata kunci | Linear search | Record ditemukan/tidak |
| Aksi perubahan | Push/pop stack LIFO | Undo/riwayat aksi |
| Perintah simpan/muat | File I/O teks | File data/laporan |

## 9. Status data (wajib)
- `VALID`: semua field yang dibutuhkan ada, tipe/rentang/kategori valid; boleh dihitung dan diranking.
- `DATA_INCOMPLETE`: ada field wajib kosong/tidak diketahui; **bukan skor 0**; tidak masuk perhitungan/ranking.
- `INVALID`: nilai di luar rentang/kategori tidak dikenal/inkonsisten; tidak masuk perhitungan/ranking.
- Aturan: data kosong/tidak diketahui => `DATA_INCOMPLETE`; nilai di luar rentang => `INVALID`.

## 10. Definisi indikator, bobot, arah, rubrik (K08 — jangan ubah bobot)

### M1 — Klasifikasi (total 100%)
| Indikator | Bobot | Satuan | Arah | Rubrik/metode |
|---|---:|---|---|---|
| Kategori pengaduan | 50% | kategori | CATEGORY | Administrasi=50; fasilitas=60; lingkungan=70; keselamatan=100; informasi=25 |
| Jenis layanan | 30% | kategori | ASSUMPTION | Gunakan kode unit layanan; definisikan peta kategori-ke-unit dan skor kesesuaian eksplisit sebelum generator dijalankan |
| Kesesuaian klasifikasi | 20% | % | BENEFIT | `score = 100*(x-min)/(max-min)`; jika max==min => 50 untuk semua record indikator tsb |

### M2 — Prioritas (total 100%)
| Indikator | Bobot | Satuan | Arah | Rubrik/metode |
|---|---:|---|---|---|
| Tingkat keparahan | 40% | level 0–4 | URGENCY | Level 0–4 = 0,25,50,75,100 |
| Dampak terhadap masyarakat | 35% | jumlah terdampak | URGENCY | `score = 100*(x-min)/(max-min)` (lebih besar = prioritas lebih tinggi); jika max==min => 50 |
| Urgensi penanganan | 25% | level 0–4 | URGENCY | Level 0–4 = 0,25,50,75,100 |

### Agregasi
- `M1 = 0.50*skor_kategori + 0.30*skor_jenis_layanan + 0.20*skor_kesesuaian`
- `M2 = 0.40*skor_keparahan + 0.35*skor_dampak + 0.25*skor_urgensi`
- `S = 0.50*M1 + 0.50*M2`
- Jumlah bobot per modul = 100%. Normalisasi min-max dilakukan di antara 30 record dalam satu dataset/skenario yang sama.

## 11. Catatan domain khusus / asumsi
- Untuk **Jenis layanan (ASSUMPTION)**: akan dibuat tabel mapping simulasi kategori->kode unit layanan yang dapat diedit dan skor kesesuaian eksplisit sebelum generator dijalankan. Mapping adalah asumsi simulasi, bukan nilai intrinsik unit layanan.
- Pengaduan **keselamatan** hanya simulasi administrasi prioritas; **bukan sistem tanggap darurat**.
- Data kosong = `DATA_INCOMPLETE` (bukan 0). Nilai luar rentang/kategori tak dikenal = `INVALID`.

## 12. Pemetaan 6 materi RPS ke fungsi aplikasi
| Materi RPS | Wujud nyata di aplikasi | Fungsi/komponen rencana |
|---|---|---|
| Sorting manual | Urutkan ranking VALID berdasarkan `S` desc (tie-breaker ID) | `selectionSortRanking()` (Selection Sort), tanpa `std::sort` |
| Searching manual | Cari pengaduan by ID/kata kunci kategori/unit | `linearSearchById()/linearSearchByKeyword()`, tanpa `std::find` |
| Pointer | Node linked list/stack memakai pointer; fungsi tukar/update pakai pointer/reference | `Node*`, parameter pointer/reference, alokasi `new`/`delete` |
| Linked List manual | Penyimpanan utama record pengaduan dinamis | `struct Node { Pengaduan data; Node* next; }`, insert/delete/traverse manual |
| Stack LIFO manual | Riwayat aksi untuk undo | `struct StackNode/array stack`, `push()`, `pop()`, `isEmpty()`, tanpa `std::stack` |
| Call Stack | Rantai pemanggilan fungsi bertingkat saat menu->proses->validasi/hitung | contoh: `main()->runMenu()->handleHitung()->hitungM1()->skorKategori()`; didemonstrasikan dengan jejak/log pemanggilan |

## 13. Risiko dan batasan
- Risiko: dokumen workbook/data dictionary sumber tidak ada di workspace; mapping jenis layanan belum disepakati user (harus eksplisit sebelum generator).
- Risiko: normalisasi min-max bergantung pada dataset 30 record; perubahan data mengubah skor.
- Batasan: kuota Codespaces/Big Pickle gratis; no billing; no secret.
- Batasan: tidak mengklaim hasil test/build sebelum dijalankan.

## 14. Acceptance criteria tahap 01
- [x] `PROJECT_SPEC.md` ada dan memuat masalah, tujuan, aktor, ruang lingkup, fitur/non-fitur, FR/NFR, IPO, status data, risiko, batasan, acceptance criteria.
- [x] Indikator/bobot/arah/rubrik/formula K08 tersalin lengkap; bobot tidak diubah.
- [x] Pemetaan 6 materi RPS ke fungsi nyata terdokumentasi.
- [x] Status `VALID/DATA_INCOMPLETE/INVALID` didefinisikan; aturan ranking hanya VALID jelas.
- [x] `AGENTS.md` dan `PROGRESS.md` dibuat.
- [x] Tidak ada coding fitur aplikasi.
