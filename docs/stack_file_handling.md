# Stack Manual & File Handling — Tahap 09 (K08)

## 1. Stack data aplikasi (manual, LIFO)
- Lokasi: `src/stack.hpp`, `src/stack.cpp` (class `ActionStack`, node pointer `StackNode`).
- Struktur: singly linked stack (`top_` pointer). Operasi:
  - `push(ActionItem)` — O(1); tolak jika penuh (`overflow`, return false).
  - `pop(ActionItem&)` — O(1); tolak jika kosong (`underflow`, return false).
  - `peek(ActionItem&)` — O(1); baca top tanpa menghapus.
  - `isEmpty()`, `isFull()`, `size()`, `capacity()`, `clear()`, `display()`.
- Kapasitas: fixed capacity (default 100 di `main`) untuk demo pemeriksaan overflow; `capacity_ <= 0` berarti tanpa batas.
- Isi item (`ActionItem`): tipe aksi (`TAMBAH/UBAH/HAPUS/LAIN`), deskripsi, snapshot `before/after` (`Candidate`) untuk undo sederhana.
- Pemakaian di aplikasi (`src/app_main.cpp`):
  - Menu 8: tampil riwayat (peek + display, urutan LIFO terbaru di atas).
  - Menu 9: Undo aksi terakhir (pop LIFO). Undo TAMBAH -> hapus ID; Undo HAPUS -> insert kembali snapshot; Undo UBAH -> kembalikan snapshot before.
- Batasan undo: undo untuk aksi mutasi data (tambah/ubah/hapus) yang punya snapshot; aksi non-mutasi hanya tercatat.

## 2. Perbedaan Stack data aplikasi vs Call Stack runtime
| Aspek | Stack data aplikasi (ActionStack) | Call Stack runtime |
|---|---|---|
| Sifat | Struktur data buatan program, eksplisit di source | Mekanisme runtime compiler/OS/CPU |
| Isi | `ActionItem` riwayat aksi user | Frame fungsi (parameter, variabel lokal, return address) |
| Kendali | Dikendalikan kode: push/pop/peek manual | Dikendalikan saat fungsi dipanggil/return |
| Tujuan | Riwayat/undo (LIFO) | Menjalankan rantai pemanggilan fungsi |
| Contoh di proyek | `history.push(...)`, menu Undo `history.pop(...)` | `main()->runMenu()->handleShowRanking()->calculateScoresForAll()->calculateScores()` |
- Keduanya LIFO, tetapi **berbeda objek**: ActionStack adalah data; call stack adalah mekanisme eksekusi.

## 3. File handling CSV (save/load)
- Lokasi: `src/io_utils.hpp/cpp` (`saveCsvFromList`, `loadCsvToList`).
- Format: CSV header tetap 11 kolom (`id,nama_pelapor,kategori,kode_unit,kesesuaian_persen,tingkat_keparahan,dampak_masyarakat,urgensi_penanganan,status_data,data_origin,seed`), 1 record per baris, angka desimal `fixed` 2 digit untuk `kesesuaian_persen` saat save. (Dataset saat ini tidak mengandung koma/kutip/newline di field.)
- Save:
  - Buka `ofstream`, tulis header + semua record dari linked list.
  - Cek error stream (`!out.good()` / `flush` gagal) -> lapor gagal.
- Load (transactional):
  1. Buka file; jika gagal -> error, data aktif tidak diubah.
  2. Baca & parse ke **linked list sementara** (`temp`), bukan ke list aktif.
  3. Validasi: header sesuai, jumlah kolom 11, parse angka ketat, rentang/kategori/kode valid, status VALID, tidak ada ID duplikat.
  4. Jika ada error (file tidak ditemukan/kosong/header salah/field kurang/tipe salah/di luar rentang/ID duplikat/I/O error) => `ok=false`, **data aktif TIDAK diganti**.
  5. Jika semua valid => commit: `list.clear()` lalu salin record dari `temp` ke list aktif.

## 4. Kasus error yang ditangani
- File tidak ditemukan / gagal buka (baca/tulis).
- File kosong / header tidak ditemukan / header tidak sesuai.
- Field kurang/lebih (jumlah kolom bukan 11).
- Tipe data salah (angka tidak bisa diparse).
- Nilai di luar rentang / kategori-kode tidak dikenal / status bukan VALID.
- ID duplikat.
- Error tulis/flush.

## 5. Uji (bukti)
- `src/selftest_stage9.cpp`: push/pop/peek/isEmpty/isFull/overflow/underflow/LIFO; undo sederhana (tambah/ubah/hapus) pada linked list; save/load roundtrip + bandingkan record; load rusak transactional (data aktif tetap); file tidak ditemukan/kosong/header salah; field kurang/ID duplikat/invalid ditolak; save error path invalid. -> `ALL_STAGE9_TESTS_PASS`.
- Smoke app: load bad file setelah load valid 30 => gagal, data aktif tetap 30; load file tidak ada => gagal; demo undo LIFO (tambah/ubah/hapus lalu undo 3x) menunjukkan urutan LIFO benar; save lalu load roundtrip 30 record.
- Regresi: selftest tahap 4/5/M1/M2/8 PASS setelah perubahan transactional load.

## 6. Keterbatasan
- Undo menyimpan snapshot record (bukan delta); cocok untuk skala data kecil (30 record).
- CSV sederhana (tanpa quoting/escaping koma) karena field domain tidak memerlukan koma.
- Load transactional menolak baris non-VALID agar dataset aktif konsisten; status incomplete/invalid tetap tervalidasi oleh `validateAndNormalize`.
