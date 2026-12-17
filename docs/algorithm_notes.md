# Catatan Algoritma — Tahap 05 (K08)

## 1. Selection Sort manual (ranking)
- Lokasi: `src/algorithms.cpp` fungsi `selectionSortRanking()`; dipakai oleh `buildRanking()` dan `showRanking()`.
- Kriteria urut (tie-break): `skorAkhir` desc, lalu `skorM1` desc, lalu `id` asc (`betterRanking()`).
- Yang ditukar: **seluruh record** `Candidate` (swap struct).
- Tidak memakai `std::sort`.

Pseudocode:
```text
selectionSortRanking(arr):
  n = arr.size
  for i from 0 to n-2:
    best = i
    for j from i+1 to n-1:
      if betterRanking(arr[j], arr[best]): best = j
    if best != i: swap(arr[i], arr[best])
```

Trace singkat (kasus tie-break, dari selftest S5-T3):
- Input: [id3,S=50,M1=40], [id2,S=70,M1=60], [id1,S=70,M1=55], [id4,S=70,M1=55]
- i=0: best=id2 (S tertinggi) -> swap -> [id2, id3, id1, id4]
- i=1: best=id1 (S sama 70, M1 55 tapi ID lebih kecil dari id4) -> swap -> [id2, id1, id3, id4]
- i=2: best=id4 (S 70 > 50) -> swap -> [id2, id1, id4, id3]
- Hasil: id2, id1, id4, id3 (sesuai tie-break).

Kompleksitas: waktu O(n^2), ruang tambahan O(1) (in-place pada array salinan).

## 2. Linear Search manual
- Lokasi: `src/algorithms.cpp` `linearSearchById()` / `linearSearchByIdConst()` dan `linearSearchByKategori()`.
- ID: traversal dari `head` sampai cocok / `nullptr`.
- Atribut domain: kategori (substring case-insensitive manual), menampilkan semua kecocokan.
- Tidak memakai `std::find`.

Pseudocode (by ID):
```text
linearSearchById(head, target):
  cur = head
  while cur != nullptr:
    if cur.data.id == target: return cur
    cur = cur->next
  return nullptr
```

Kompleksitas: waktu O(n), ruang tambahan O(1).

## 3. Call Stack (runtime, nyata)
Call stack nyata lewat rantai pemanggilan fungsi (bukan struktur data buatan):
- `main()` -> `runMenu()` (`src/app_main.cpp`)
- `runMenu()` -> `handleShowRanking()` (menu 9)
- `handleShowRanking()` -> `calculateScoresForAll()` -> `calculateScores()` (hitung per record)
- `handleShowRanking()` -> `showRanking()` -> `buildRanking()` -> `selectionSortRanking()`

Bukti eksekusi: menu 9 pada smoke test menghasilkan tabel ranking (hasil aktual tercatat di log pengujian tahap 05).

## 4. Kasus uji yang dicakup
- Selection sort: kosong, 1 elemen, urutan terbalik/acak, tie-break (S sama, M1 sama, ID beda).
- Linear search: ditemukan, tidak ditemukan, keyword kategori cocok/tidak cocok.
- Ranking: skip `DATA_INCOMPLETE/INVALID`, hanya VALID.
- Bukti: `/tmp/k08_selftest_s5` -> `ALL_STAGE5_TESTS_PASS`; smoke app load+ranking+search ID/kategori.
