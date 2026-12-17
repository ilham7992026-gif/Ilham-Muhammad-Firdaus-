# PROGRESS.md — K08 Pengelolaan Pengaduan dan Layanan Publik

## Status tahap (12 tahap)
| Tahap | Prompt | Status | Bukti/hasil aktual | Catatan |
|---:|---|---|---|---|
| 01 | Analisis kebutuhan & spesifikasi | DONE | `PROJECT_SPEC.md`, `AGENTS.md`, `PROGRESS.md`. | Workbook/data dictionary sumber tidak ditemukan di workspace (`find`). |
| 02 | Desain IPO & flowchart | DONE | `docs/design.md`. | Mapping jenis layanan ASSUMPTION (perlu konfirmasi sebelum tahap 03; sudah didefinisikan eksplisit). |
| 03 | Generator 30 data sintetis C++17 | DONE | `tools/generate_data.cpp`, `data/dataset_synthetic.csv`, `docs/data_dictionary.md`. | Compile/run PASS, 30 row VALID, seed 42, reproducible. |
| 04 | Pointer + Linked List + CRUD | DONE | `src/linked_list.*`, `src/io_utils.*`, `src/app_main.cpp`, `src/selftest.cpp`, `docs/linked_list.md`. | Selftest PASS; smoke CRUD/load CSV PASS. |
| 05 | Sort + Search + Call Stack | DONE | `src/algorithms.hpp/.cpp`, update `src/app_main.cpp`, `src/selftest_stage5.cpp`, `docs/algorithm_notes.md`. | Selection Sort manual + Linear Search manual + call stack nyata. Selftest PASS; smoke ranking/search PASS. |
| 06 | Implementasi M1 | DONE | `src/m1.hpp/.cpp`, update `src/algorithms.cpp`, `src/selftest_m1.cpp`, `docs/m1_method.md`. | Konversi M1 terpisah + bobot 50/30/20 + test min/max/tengah/max==min/kosong/invalid/manual. |
| 07 | Implementasi M2 | DONE | `src/m2.hpp/.cpp`, update `src/algorithms.cpp`, `src/selftest_m2.cpp`, `docs/m2_method.md`. | Konversi M2 terpisah + bobot 40/35/25 + test ordinal/batas/max==min/kosong/invalid/manual. |
| 08 | Integrasi menu + ranking | DONE | `src/app_main.cpp`, `src/stack.hpp/.cpp`, `src/io_utils.*` (save/statusReason), `src/selftest_stage8.cpp`. | Menu terintegrasi (CRUD/hitung/ranking/cari/riwayat/simpan/muat/keluar), formula final `S=0.50*M1+0.50*M2`, hanya VALID ranking, alasan non-VALID tampil, validasi input/EOF. |
| 09 | Stack + file handling | TODO | - | - |
| 10 | Pengujian | TODO | - | - |
| 11 | Validasi sensitivitas | TODO | - | - |
| 12 | Dokumentasi + demo + audit | TODO | - | Butuh persetujuan publikasi eksplisit sebelum push/Pages. |

## Log tahap 01
- 2026-12-16: baca `00_README.md`, `01_analisis_spesifikasi.md`; cek repo/sumber. Buat `AGENTS.md`,`PROJECT_SPEC.md`,`PROGRESS.md`. Build/test: NOT RUN.

## Log tahap 02
- 2026-12-16: baca `02_desain_ipo_flowchart.md`+spec; buat `docs/design.md`. Build/test: NOT RUN.

## Log tahap 03
- 2026-12-16: buat `tools/generate_data.cpp`, generate CSV, buat `docs/data_dictionary.md`.
- Bukti: `g++ -std=c++17 -Wall -Wextra -pedantic tools/generate_data.cpp -o /tmp/generate_data` PASS; run `OK: generated 30 records... seed=42`; validasi 30 row/unik/range/VALID/SYNTHETIC/42; repro diff identik.

## Log tahap 04
- 2026-12-16: implement linked list manual + CRUD + CSV loader.
- Bukti: compile app/selftest PASS; `/tmp/k08_selftest` -> `ALL_TESTS_PASS` (empty/1/many/dup/update/delete all pos/load 30/bad row no partial/dup file). Smoke app: load 30, find 1/999, delete->29, clear->0.

## Log tahap 05
- Tanggal: 2026-12-16
- Aksi: baca `05_sort_search_callstack.md`; tambah `src/algorithms.hpp/.cpp` (Selection Sort manual, Linear Search by ID+kategori, hitung skor, build/show ranking); update `src/app_main.cpp` (menu search/sort/ranking + call stack nyata); tambah `src/selftest_stage5.cpp`; buat `docs/algorithm_notes.md`.
- File dibuat/diubah: `src/algorithms.hpp`, `src/algorithms.cpp`, `src/app_main.cpp`, `src/selftest_stage5.cpp`, `docs/algorithm_notes.md`, `PROGRESS.md`.
- Perintah & hasil:
  - `g++ -std=c++17 -Wall -Wextra -pedantic src/linked_list.cpp src/io_utils.cpp src/algorithms.cpp src/app_main.cpp -o /tmp/k08_app_s5` -> **PASS**.
  - `g++ -std=c++17 -Wall -Wextra -pedantic src/linked_list.cpp src/io_utils.cpp src/algorithms.cpp src/selftest_stage5.cpp -o /tmp/k08_selftest_s5` -> **PASS**.
  - `/tmp/k08_selftest_s5` -> **PASS** (`ALL_STAGE5_TESTS_PASS`: sort empty/1/tie-break, search ID found/not found, search kategori found/not found, ranking skip non-VALID, showRanking smoke).
  - Smoke app: load 30 + hitung skor + ranking (VALID=30, urut desc S dengan tie-break) -> **PASS**; search ID 5 found, ID 999 not found, search kategori "Keselamatan" 6 record -> **PASS**.
- Build/test: **PASS**.
- Kendala: perhitungan skor saat ini masih minimal (untuk demo ranking tahap 05) dan akan dipertegas sesuai modul M1/M2 pada tahap 06/07; workbook sumber tidak ada.
- Next: tahap 06 setelah user instruksikan.

## Log tahap 06
- Tanggal: 2026-12-16
- Aksi: baca `06_implementasi_m1.md`; implementasi modul M1 terpisah (`src/m1.hpp/.cpp`); integrasi ke `calculateScores()`; tambah `src/selftest_m1.cpp`; tulis `docs/m1_method.md`.
- File dibuat/diubah: `src/m1.hpp`, `src/m1.cpp`, `src/algorithms.cpp`, `src/selftest_m1.cpp`, `docs/m1_method.md`, `PROGRESS.md`.
- Perintah & hasil:
  - `g++ -std=c++17 -Wall -Wextra -pedantic src/linked_list.cpp src/io_utils.cpp src/m1.cpp src/algorithms.cpp src/app_main.cpp -o /tmp/k08_app_m1` -> **PASS**.
  - `g++ -std=c++17 -Wall -Wextra -pedantic src/m1.cpp src/selftest_m1.cpp -o /tmp/k08_selftest_m1` -> **PASS**.
  - `/tmp/k08_selftest_m1` -> **PASS** (`ALL_M1_TESTS_PASS`: mapping kategori, kosong/tidak dikenal, jenis layanan sesuai/mismatch/kosong/invalid, BENEFIT min/max/tengah/max==min, kosong/luar rentang, bobot & contoh manual).
  - Cek manual (program kecil): Keselamatan+KES01+kesesuaian 80 (min50 max100) => `100.00 100.00 60.00 92.00` (M1=92.00) -> **PASS**.
  - Regresi tahap 05: compile+`/tmp/k08_selftest_s5_reg` -> **PASS** (`ALL_STAGE5_TESTS_PASS`).
- Build/test: **PASS**.
- Kendala: M2 masih minimal (akan tahap 07); mapping jenis layanan tetap ASSUMPTION eksplisit; workbook sumber tidak ada.
- Next: tahap 07 setelah user instruksikan.

## Log tahap 07
- Tanggal: 2026-12-16
- Aksi: baca `07_implementasi_m2.md`; implementasi modul M2 terpisah (`src/m2.hpp/.cpp`); integrasi ke `calculateScores()`; tambah `src/selftest_m2.cpp`; tulis `docs/m2_method.md`.
- File dibuat/diubah: `src/m2.hpp`, `src/m2.cpp`, `src/algorithms.cpp`, `src/selftest_m2.cpp`, `docs/m2_method.md`, `PROGRESS.md`.
- Perintah & hasil:
  - `g++ -std=c++17 -Wall -Wextra -pedantic src/linked_list.cpp src/io_utils.cpp src/m1.cpp src/m2.cpp src/algorithms.cpp src/app_main.cpp -o /tmp/k08_app_m2` -> **PASS**.
  - `g++ -std=c++17 -Wall -Wextra -pedantic src/m2.cpp src/selftest_m2.cpp -o /tmp/k08_selftest_m2` -> **PASS**.
  - `/tmp/k08_selftest_m2` -> **PASS** (`ALL_M2_TESTS_PASS`: ordinal keparahan/urgensi 0-4, kosong/luar rentang, dampak BENEFIT min/max/tengah/max==min, dampak negatif/kosong, bobot & contoh manual).
  - Cek manual: keparahan 4, dampak 110 (min0 max220), urgensi 3 => `100.00 50.00 75.00 76.25` (M2=76.25) -> **PASS**.
  - Regresi: `/tmp/k08_selftest_m1_reg` -> `ALL_M1_TESTS_PASS`; `/tmp/k08_selftest_s5_reg2` -> `ALL_STAGE5_TESTS_PASS`.
- Build/test: **PASS**.
- Kendala: integrasi menu akhir/ranking penuh tahap 08 belum; workbook sumber tidak ada.
- Next: tahap 08 setelah user instruksikan.

## Log tahap 08
- Tanggal: 2026-12-16
- Aksi: baca `08_integrasi_menu_ranking.md`; integrasi menu console penuh (CRUD, hitung M1/M2/S, ranking, cari, riwayat stack, simpan/muat CSV, keluar); tambah `ActionStack` manual; tambah `saveCsvFromList`/`statusReason`; tambah selftest tahap 8.
- File dibuat/diubah: `src/app_main.cpp`, `src/stack.hpp`, `src/stack.cpp`, `src/io_utils.hpp`, `src/io_utils.cpp`, `src/selftest_stage8.cpp`, `PROGRESS.md`.
- Perintah & hasil:
  - `g++ -std=c++17 -Wall -Wextra -pedantic src/linked_list.cpp src/io_utils.cpp src/m1.cpp src/m2.cpp src/algorithms.cpp src/stack.cpp src/app_main.cpp -o /tmp/k08_app_s8` -> **PASS**.
  - `g++ -std=c++17 -Wall -Wextra -pedantic src/linked_list.cpp src/io_utils.cpp src/m1.cpp src/m2.cpp src/algorithms.cpp src/stack.cpp src/selftest_stage8.cpp -o /tmp/k08_selftest_s8` -> **PASS**.
  - `/tmp/k08_selftest_s8` -> **PASS** (`ALL_STAGE8_TESTS_PASS`: load 30 + ranking VALID-only/sorted, non-VALID excluded, save/load roundtrip, stack LIFO, ranking counts smoke).
  - Smoke E2E app (piped): tampil list kosong; muat dataset 30; input `abc` -> "Pilihan tidak valid"; pilihan `99` -> "Pilihan tidak dikenal"; hitung skor -> `VALID=30, DATA_INCOMPLETE=0, INVALID=0, S=0.50*M1+0.50*M2`; ranking tampil 30 record terurut; cari ID 1 ditemukan; riwayat tampil; simpan default -> OK.
- Build/test: **PASS**.
- Kendala: menu 9 saat ini simpan CSV data (bukan undo stack); "riwayat" = log aksi (stack LIFO manual) bukan undo state penuh (undo penuh bisa tahap 09). `showAll` menampilkan skor via to_string (presisi panjang) tapi ranking sudah 2 desimal.
- Next: tahap 09 setelah user instruksikan.
