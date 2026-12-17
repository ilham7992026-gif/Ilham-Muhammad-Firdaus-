# Panduan Demo (8–12 menit) — K08

Target: menunjukkan build, data 30, CRUD, hitung skor, ranking, search, sorting, pointer, linked list, stack, call stack, save/load.

## Persiapan (1 menit)
```bash
cd /workspaces/Ilham-Muhammad-Firdaus-
g++ -std=c++17 -Wall -Wextra -pedantic src/linked_list.cpp src/io_utils.cpp src/m1.cpp src/m2.cpp src/algorithms.cpp src/stack.cpp src/app_main.cpp -o /tmp/k08_app
/tmp/k08_app
```

## Skenario demo
1. **Load 30 data** (menu 11, enter untuk default `data/dataset_synthetic.csv`) — tampil "loaded 30, OK". Tunjukkan menu 1 (tampil semua) singkat.
2. **CRUD + Linked List + Pointer**: tambah (2) ID 31 valid; ubah (3) ID 31; hapus (4) ID 31. Jelaskan: data disimpan di singly linked list manual (`Node* next`, new/delete).
3. **Hitung skor** (menu 5) — tampil jumlah VALID/DATA_INCOMPLETE/INVALID dan formula `S=0.50*M1+0.50*M2`.
4. **Ranking + Selection Sort manual** (menu 6) — tabel terurut S desc (tie-break M1 desc, ID asc), hanya VALID. Sebut: `selectionSortRanking()` manual, swap seluruh record.
5. **Searching manual** (menu 7) — cari ID (ada/tidak ada), lalu cari kategori "Keselamatan". Sebut: linear search traversal pointer.
6. **Call Stack**: jelaskan rantai `main()->runMenu()->handleShowRanking()->calculateScoresForAll()->calculateScores()` / `->showRanking()->buildRanking()->selectionSortRanking()` (tunjuk source singkat).
7. **Stack LIFO**: lakukan tambah/ubah/hapus satu record, buka menu 8 (riwayat, top/peek), lalu menu 9 Undo beberapa kali — tunjuk urutan LIFO terbalik.
8. **Save/Load** (menu 10 simpan ke `/tmp/demo.csv`, menu 11 muat kembali) — tunjuk sukses. (Opsional) muat path salah untuk tunjuk pesan error & data aktif tidak diganti (transactional).
9. **Tutup** (0). Sebut batasan: data sintetis, simulasi UAS.

## Poin bukti materi RPS
- Selection Sort: `src/algorithms.cpp:selectionSortRanking`.
- Linear Search: `src/algorithms.cpp:linearSearchById/linearSearchByKategori`.
- Pointer: `Node*`, `ActionStack* top_`, parameter reference.
- Linked List: `src/linked_list.*`.
- Stack LIFO: `src/stack.*` + menu 8/9.
- Call Stack: rantai fungsi di atas (runtime).

## Demo web (opsional, 1-2 menit)
Buka `web/index.html` lokal atau URL `WEB_DEMO_URL.txt` (jika aktif). Tunjukkan tabel, ranking, cari, tambah/undo, status non-VALID. Tekankan: web statis JS, C++17 acuan utama.
