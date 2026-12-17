# Test Plan & Hasil Aktual — Tahap 10 (K08)

## Lingkup
- Target: aplikasi console C++17 K08 (`src/`), dataset `data/dataset_synthetic.csv` (30 sintetis, seed 42).
- Build: `g++ -std=c++17 -Wall -Wextra -pedantic` (clean build di `/tmp/k08build`).
- Catatan bukti: hanya hasil yang benar-benar dijalankan ditandai PASS/FAIL. Web demo (`web/`) belum ada => pengujian web/parity browser: NOT RUN.

## Ringkasan eksekusi (aktual)
| ID | Area | Hasil | Bukti |
|---|---|---|---|
| BLD-01 | Clean build app + semua selftest (-Wall -Wextra -pedantic) | PASS | semua compile EXIT:0 |
| ST-01 | Selftest tahap 4 (linked list/CRUD/load dasar) | PASS | `ALL_TESTS_PASS` |
| ST-02 | Selftest tahap 5 (Selection Sort/Linear Search/call stack/ranking skip non-VALID) | PASS | `ALL_STAGE5_TESTS_PASS` |
| ST-03 | Selftest M1 (kategori/jenis layanan/benefit/bobot/manual) | PASS | `ALL_M1_TESTS_PASS` |
| ST-04 | Selftest M2 (ordinal/batas/dampak benefit/max==min/bobot/manual) | PASS | `ALL_M2_TESTS_PASS` |
| ST-05 | Selftest tahap 8 (menu integration logic: load/ranking/save-load/stack) | PASS | `ALL_STAGE8_TESTS_PASS` |
| ST-06 | Selftest tahap 9 (stack push/pop/peek/overflow/underflow/LIFO, undo, roundtrip, transactional load, error file) | PASS | `ALL_STAGE9_TESTS_PASS` |
| DAT-01 | Dataset 30 record, ID unik 1..30, semua VALID, seed 42, kategori lengkap, boundary, mismatch | PASS | `/tmp/check_dataset` output: ok=1 loaded=30 count=30 unique_ids=30 cats=5 sev0/4 urg0/4 damp0 kes100=1 mismatch=4 |
| E2E-01 | Menu E2E: tampil kosong, load 30, tambah/ubah/hapus, hitung, ranking, cari ID/kategori, riwayat, save, keluar | PASS | `/tmp/k08_app < /tmp/k08_e2e.txt` EXIT:0; output menunjukkan alur sukses |
| E2E-02 | Input menu tidak valid (`abc`/`99`) ditolak | PASS | smoke tahap 8 sebelumnya: "Pilihan tidak valid"/"Pilihan tidak dikenal" (tercatat di log tahap 8) |
| FIL-01 | Load file tidak ditemukan | PASS | smoke: "gagal membuka file..., data aktif TIDAK diganti, tetap 0" |
| FIL-02 | Load file rusak setelah data aktif ada (transactional) | PASS | smoke: baris rusak -> GAGAL, "Data aktif dipertahankan. Jumlah record tetap: 30" |
| FIL-03 | Save lalu load roundtrip (file hasil save) | PASS | save `/tmp/k08_rt_manual.csv` (30) lalu load kembali 30 OK |
| STK-01 | Demo stack LIFO nyata (tambah/ubah/hapus lalu undo 3x) | PASS | output: peek/top HAPUS; undo urutan HAPUS->UBAH->TAMBAH (LIFO) |
| WEB-01 | Uji fungsi web demo di browser | NOT RUN | folder `web/` belum ada (tahap 12) |
| WEB-02 | Parity M1/M2/S/ranking/search/status C++ vs web | NOT RUN | folder `web/` belum ada; `TEST_PARITY.md` belum dibuat |

## Detail kasus uji

### A. Build & kualitas kompilasi
- BLD-01: Clean build C++17 dengan `-Wall -Wextra -pedantic`.
  - Prasyarat: source ada.
  - Perintah: compile `k08_app` + 6 selftest ke `/tmp/k08build`.
  - Expected: EXIT 0 tanpa error.
  - Actual: EXIT 0 untuk semua target. (warning hanya dari file checker sementara `/tmp/check_dataset.cpp` saat versi pertama; diperbaiki, build checker ulang EXIT 0; source proyek tidak mengeluarkan warning).
  - Status: PASS.

### B. CRUD / Linked List / Pointer
- ST-01 mencakup: empty list, insert 1/many, duplicate ID ditolak, update ada/tidak ada, delete head/middle/tail/last, clear, pointer next traversal implisit. PASS.
- E2E-01: tambah ID 31 (berhasil), ubah ID 31 (berhasil), hapus ID 31 (berhasil). PASS.

### C. Validasi / status data
- ST-01/ST-06: bad row/field kurang/tipe salah/out-of-range/ID duplikat -> load ditolak (transactional, no partial). PASS.
- ST-03/ST-04: kosong => `DATA_INCOMPLETE`; luar rentang/kategori tak dikenal => `INVALID`; max==min => 50. PASS.
- ST-05/ST-06: ranking hanya VALID; DATA_INCOMPLETE/INVALID dihitung terpisah/tidak masuk ranking. PASS.
- E2E-02: input non-angka/di luar pilihan ditolak. PASS.

### D. Skor M1/M2/final
- ST-03 (M1): kategori map (Adm=50,Fas=60,Ling=70,Kes=100,Info=25); jenis layanan ASSUMPTION (sesuai=100, mismatch=50, kosong=incomplete, bad=invalid); kesesuaian BENEFIT min/max/tengah/max==min; bobot 50/30/20; contoh manual Kes+KES01+80(min50,max100)=92.00. PASS.
- ST-04 (M2): keparahan/urgensi ordinal 0-4 (0,25,50,75,100); dampak BENEFIT min/max/tengah/max==min; kosong/negatif/luar rentang; bobot 40/35/25; contoh manual (4,110 pada 0-220,3)=76.25. PASS.
- Rumus final: `S = 0.50*M1 + 0.50*M2` (di `calculateScores()`; dipakai ranking). PASS (tercover ST-05/ST-06/E2E).

### E. Sorting / Searching / Call Stack
- ST-02: Selection Sort manual (empty/1/tie-break skorAkhir desc, M1 desc, ID asc), swap seluruh record; Linear Search ID found/not found; Linear Search kategori found/not found; ranking skip non-VALID. PASS.
- ST-06/E2E: ranking tampil urut; search ID 1 ditemukan. PASS.
- Call stack nyata: `main()->runMenu()->handleShowRanking()->calculateScoresForAll()/calculateScores()` dan `->showRanking()->buildRanking()->selectionSortRanking()` (terlihat di source + smoke ranking). PASS (bukti kode+eksekusi).

### F. Stack / File handling
- ST-06: push/pop/peek/isEmpty/isFull/size/capacity/clear/display; overflow ditolak; underflow aman; LIFO terverifikasi; undo tambah/ubah/hapus pada linked list. PASS.
- STK-01: demo interaktif menu 8/9 menunjukkan LIFO (top=HAPUS, undo hapus->ubah->tambah). PASS.
- ST-01/ST-06/FIL-01/02/03: save/load CSV, roundtrip banding record, file not found/kosong/header salah/field kurang/duplikat/invalid, save error path invalid, transactional (data aktif tidak diganti saat gagal). PASS.

### G. Dataset 30 sintetis
- DAT-01: 30 baris data, 30 ID unik, semua VALID, seed=42, 5 kategori hadir, ada boundary (sev 0/4, urg 0/4, dampak 0, kesesuaian 100), ada 4 mismatch kategori-unit (uji ASSUMPTION jenis layanan), relasi dibangun oleh generator (terdokumentasi di `docs/data_dictionary.md`). PASS.

## Kasus batas / negatif (ringkas)
| Kasus | Hasil |
|---|---|
| List kosong (tampil/delete/update/search/ranking) | PASS (selftest/smoke) |
| 1 elemen | PASS (selftest) |
| Duplikat ID (insert/load file) | PASS (ditolak) |
| ID tidak ditemukan (search/update/delete) | PASS |
| Nilai batas (min/max ordinal, 0/100, 0/4) | PASS |
| Invalid (rentang/kategori/kode/tipe/kolom) | PASS (ditolak/INVALID) |
| DATA_INCOMPLETE (field kosong) | PASS (tidak masuk ranking) |
| Tie ranking (S sama -> M1 -> ID) | PASS (selftest sort) |
| File not found/kosong/rusak/duplikat | PASS |
| Stack overflow/underflow | PASS |

## Defect / isu
- Defect ditemukan saat E2E (tahap 10): input manual tambah/ubah di `src/app_main.cpp` (`inputCandidateInteractive`) tidak mereset `statusData` sebelum validasi, sehingga record valid bisa terdeteksi sebagai `DATA_INCOMPLETE` (status eksplisit). 
  - Perbaikan: set `c.statusData = "";` sebelum `validateAndNormalize()` (tanpa ubah formula/bobot).
  - Verifikasi pasca-fix: rebuild app (`-Wall -Wextra -pedantic`) PASS; smoke E2E tambah ID 31 -> `Status data: VALID (ok)`, hitung -> `VALID=31`, ranking menampilkan 31 VALID. (selftest tidak terdampak karena tidak memakai `app_main.cpp`; selftest sudah PASS sebelum fix).
- Isu diketahui (bukan defect baru): `web/` belum ada sehingga pengujian web/parity NOT RUN (sesuai scope tahap 12). Workbook sumber tidak ada di workspace (kendala awal).
- Tidak ada perubahan formula/bobot.

## Perintah utama yang dijalankan
- Build: `g++ -std=c++17 -Wall -Wextra -pedantic ... -o /tmp/k08build/<target>` (app + 6 selftest) -> EXIT 0.
- Run: `/tmp/k08build/selftest*` -> semua `ALL_*_PASS`.
- E2E: `/tmp/k08build/k08_app < /tmp/k08_e2e.txt` -> EXIT 0.
- Smoke: load bad/not-found/save-roundtrip/undo-LIFO via piped input -> sesuai harapan.
- Cek dataset: compile+run `/tmp/check_dataset.cpp` -> ok=1 count=30 unique 30 cats 5 mismatch 4.
