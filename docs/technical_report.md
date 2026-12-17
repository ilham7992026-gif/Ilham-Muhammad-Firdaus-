# Laporan Teknis — K08 Pengelolaan Pengaduan & Layanan Publik

## 1. Masalah & kebutuhan
Pengaduan publik beragam (kategori, keparahan, dampak, urgensi) sehingga perlu simulasi pengelolaan terstruktur untuk klasifikasi/prioritas. Kebutuhan lengkap: `PROJECT_SPEC.md`. Aktor: operator console; dosen/penguji.

## 2. Desain (IPO/Flowchart)
Ringkas IPO: input (menu/dataset CSV 30, seed 42) -> proses (validasi status, hitung M1/M2/S, Selection Sort ranking, Linear Search, CRUD linked list, stack undo, save/load transactional) -> output (tabel, ranking VALID, pesan). Detail: `docs/design.md`. Peta modul: M1 (kategori, jenis layanan ASSUMPTION, kesesuaian BENEFIT) & M2 (keparahan ordinal, dampak BENEFIT/URGENCY, urgensi ordinal).

## 3. Struktur data
- `Candidate` (record): id, nama_pelapor fiktif, kategori, kodeUnit, kesesuaianPersen, tingkatKeparahan, dampakMasyarakat, urgensiPenanganan, statusData, skorM1/M2/S.
- `Node` singly linked list manual (`Node* next`) — penyimpanan utama, CRUD via pointer.
- `ActionStack` manual (linked nodes) LIFO untuk riwayat/undo (snapshot before/after).
- `std::vector` hanya salinan sementara untuk selection sort ranking (bukan pengganti linked list).

## 4. Formula
- M1 = 0.50*Kategori + 0.30*JenisLayanan + 0.20*Kesesuaian. (Kategori: Adm50/Fas60/Ling70/Kes100/Info25; JenisLayanan: sesuai peta=100 mismatch=50, ASSUMPTION; Kesesuaian: BENEFIT min-max).
- M2 = 0.40*Keparahan + 0.35*Dampak + 0.25*Urgensi. (Keparahan/Urgensi ordinal 0-4 => 0,25,50,75,100; Dampak BENEFIT min-max).
- S = 0.50*M1 + 0.50*M2. Tampil 2 desimal; presisi internal double; jangan bulatkan sebelum agregasi. Hanya VALID dihitung/diranking.

## 5. Generator data sintetis
`tools/generate_data.cpp` (C++17, mt19937 seed 42) menghasilkan `data/dataset_synthetic.csv` tepat 30 record, semua VALID, ID unik, 5 kategori hadir, boundary & mismatch disengaja. Reproducible (seed sama). Detail: `docs/data_dictionary.md`.

## 6. Penerapan 6 materi RPS
| Materi | Wujud | File/fungsi | Bukti |
|---|---|---|---|
| Sorting manual (Selection Sort) | Ranking S desc, tie-break M1 desc, ID asc; swap seluruh record | `src/algorithms.cpp` `selectionSortRanking`, `buildRanking` | selftest_stage5 PASS, ranking tampil |
| Searching manual (Linear Search) | Cari by ID & by kategori (substring case-insensitive) | `src/algorithms.cpp` `linearSearchById/Const`, `linearSearchByKategori` | selftest_stage5 PASS, menu cari |
| Pointer | Node*/top_*, pointer/reference param, new/delete | `linked_list.*`, `stack.*`, `algorithms.cpp` | build PASS, CRUD/stack berjalan |
| Linked List manual | Singly linked list CRUD + traversal | `src/linked_list.hpp/.cpp` | selftest PASS |
| Stack LIFO manual | push/pop/peek/isEmpty/isFull/capacity/clear; undo | `src/stack.hpp/.cpp`, menu 8/9 | selftest_stage9 PASS, demo undo |
| Call Stack | Rantai pemanggilan bertingkat | `main()->runMenu()->handleShowRanking()->calculateScoresForAll()->calculateScores()`; `...->showRanking()->buildRanking()->selectionSortRanking()` | source + smoke ranking |

## 7. Implementasi
- `src/linked_list.*` (CRUD), `io_utils.*` (parse/validasi CSV, save, load transactional), `m1.*`/`m2.*` (konversi+agregasi), `algorithms.*` (hitung/sort/search/ranking), `stack.*` (LIFO), `app_main.cpp` (menu). C++17 stdlib only.

## 8. Pengujian
Build clean `-Wall -Wextra -pedantic` PASS. Selftest: s4/s5/m1/m2/s8/s9 ALL PASS. E2E menu & smoke (bad file/not found/roundtrip/undo LIFO) PASS. 1 defect (statusData manual input) ditemukan & diperbaiki+reverify. Detail: `docs/test_plan.md`.

## 9. Validasi & sensitivitas
Validator C++17 (`tools/validate_dataset.cpp`): 30 record OK, ID unik, rentang/kategori/status/seed OK, boundary+mismatch OK, statistik deskriptif, max==min aman (skor 50), outlier IQR none. Sensitivitas WHAT-IF (baseline 0.50/0.50 tidak diubah; 0.6/0.4..0.3/0.7): Top1/Top3 stabil, max rank move 6 (ID13). Detail: `docs/validation_report.md`.

## 10. Keterbatasan
Data sintetis (bukan empiris/kausal). Mapping jenis layanan ASSUMPTION. Keselamatan = simulasi administrasi, bukan tanggap darurat. Normalisasi min-max bergantung dataset aktif. Web demo statis (JS) bukan eksekusi binary C++; parity logika/status/ranking PASS dengan catatan pembulatan tampilan .125 (lihat `TEST_PARITY.md`); uji klik GUI browser: NOT RUN. Workbook sumber tidak ada di workspace.

## 11. Jejak bukti
Lihat `PROGRESS.md`, `docs/test_plan.md`, `docs/validation_report.md`, `TEST_PARITY.md`.
