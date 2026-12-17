# K08 — Pengelolaan Pengaduan dan Layanan Publik (UAS Algoritma)

Proyek C++17 (console) + demo web statis untuk simulasi klasifikasi/prioritas pengaduan layanan publik. **Simulasi UAS/edukasi**: data sintetis, bukan kebijakan resmi, bukan sistem tanggap darurat, bukan bukti empiris.

## Ringkas
- Modul: **M1-Klasifikasi**, **M2-Prioritas**. Formula akhir: `S = 0.50*M1 + 0.50*M2`.
- Data: tepat **30 record sintetis**, seed `42`, reproducible (`data/dataset_synthetic.csv`).
- 6 materi RPS: Selection Sort manual, Linear Search manual, Pointer, Linked List manual, Stack LIFO manual, Call Stack fungsi bertingkat.
- Status data: `VALID`, `DATA_INCOMPLETE`, `INVALID` (non-VALID tidak masuk perhitungan/ranking).

## Kebutuhan
- g++ (C++17), Linux/Codespaces. Tidak ada dependency berbayar.

## Build & Run (Codespaces)
```bash
# build app
g++ -std=c++17 -Wall -Wextra -pedantic src/linked_list.cpp src/io_utils.cpp src/m1.cpp src/m2.cpp src/algorithms.cpp src/stack.cpp src/app_main.cpp -o /tmp/k08_app
# jalankan
/tmp/k08_app
```
Perintah cepat (setelah build): muat data `data/dataset_synthetic.csv` lewat menu 11, lalu hitung/ranking.

## Build & Run selftest
```bash
mkdir -p /tmp/k08build
g++ -std=c++17 -Wall -Wextra -pedantic src/linked_list.cpp src/io_utils.cpp src/m1.cpp src/m2.cpp src/algorithms.cpp src/stack.cpp src/selftest.cpp -o /tmp/k08build/selftest
g++ -std=c++17 -Wall -Wextra -pedantic src/linked_list.cpp src/io_utils.cpp src/m1.cpp src/m2.cpp src/algorithms.cpp src/stack.cpp src/selftest_stage5.cpp -o /tmp/k08build/selftest_stage5
g++ -std=c++17 -Wall -Wextra -pedantic src/m1.cpp src/selftest_m1.cpp -o /tmp/k08build/selftest_m1
g++ -std=c++17 -Wall -Wextra -pedantic src/m2.cpp src/selftest_m2.cpp -o /tmp/k08build/selftest_m2
g++ -std=c++17 -Wall -Wextra -pedantic src/linked_list.cpp src/io_utils.cpp src/m1.cpp src/m2.cpp src/algorithms.cpp src/stack.cpp src/selftest_stage8.cpp -o /tmp/k08build/selftest_stage8
g++ -std=c++17 -Wall -Wextra -pedantic src/linked_list.cpp src/io_utils.cpp src/m1.cpp src/m2.cpp src/algorithms.cpp src/stack.cpp src/selftest_stage9.cpp -o /tmp/k08build/selftest_stage9
/tmp/k08build/selftest && /tmp/k08build/selftest_stage5 && /tmp/k08build/selftest_m1 && /tmp/k08build/selftest_m2 && /tmp/k08build/selftest_stage8 && /tmp/k08build/selftest_stage9
```

## Struktur folder
```
data/                 dataset_synthetic.csv (30), output_saved.csv
docs/                 desain, data dictionary, metode M1/M2, algorithm notes, test/validation, web demo (copy)
src/                  source C++17 (linked_list, io_utils, m1, m2, algorithms, stack, app_main, selftest*)
tools/                generate_data.cpp, validate_dataset.cpp
web/                  demo web statis (index.html, style.css, app.js)
README.md             panduan ini
PROJECT_SPEC.md       spesifikasi
AGENTS.md             aturan kerja
PROGRESS.md           status/bukti
TEST_PARITY.md        parity C++ vs web
WEB_DEMO_URL.txt      status URL GitHub Pages
```

## Cara memakai dataset
- Default: `data/dataset_synthetic.csv` (30 row, VALID, seed 42).
- Muat via menu **11** (path default). Simpan via menu **10** (default `data/output_saved.csv`).
- Regenerasi dataset: `g++ -std=c++17 -Wall -Wextra -pedantic tools/generate_data.cpp -o /tmp/generate_data && /tmp/generate_data`.

## Demo Web (GitHub Pages)
- URL: lihat `WEB_DEMO_URL.txt`. **Status saat ini: NOT VERIFIED / belum dipublikasikan** (butuh persetujuan publikasi eksplisit + push + aktivasi Pages + verifikasi tanpa login).
- File web: `web/` (sumber) dan salinan `docs/` (untuk opsi Pages folder `/docs`).
- Fitur yang bisa dicoba: lihat 30 data, hitung/ranking M1/M2/S, cari (ID/kategori), tambah/ubah/hapus, undo stack (LIFO), status VALID/DATA_INCOMPLETE/INVALID.
- Batasan: GitHub Pages statis (HTML/CSS/JS), **bukan** eksekusi binary C++/backend. Logika JS diselaraskan dengan C++; bukti di `TEST_PARITY.md`. C++17 tetap acuan utama.

## Cara dosen mengakses
1. Buka URL di `WEB_DEMO_URL.txt` (jika sudah aktif) untuk mencoba demo tanpa login.
2. Untuk audit algoritma, buka repo dan jalankan C++17 di Codespaces (perintah di atas).

## Troubleshooting
- Build gagal: pastikan g++ tersedia dan perintah dijalankan dari root repo.
- Load gagal: cek path CSV; loader transactional (data aktif tidak diganti jika file rusak).
- Skor 0 semua: jalankan menu 5 (Hitung skor) atau 6 (Ranking) setelah muat data.
- Non-VALID tidak muncul di ranking: memang sesuai aturan (hanya VALID).
- Pages tidak aktif: butuh repo public + izin + aktivasi Settings > Pages; jangan klaim aktif tanpa verifikasi.

## Batasan/etika
Data sintetis, bukan data nyata. Formula/rubrik/bobot = simulasi UAS, bukan kebijakan resmi/standar keselamatan/diagnosis/bukti empiris. Jangan simpan secret/PII di repo.
