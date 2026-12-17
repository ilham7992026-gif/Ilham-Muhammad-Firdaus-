# Pemetaan 6 Materi RPS — K08

| Materi RPS | Wujud di program | File / fungsi | Bukti eksekusi |
|---|---|---|---|
| Sorting manual (Selection Sort) | Urut ranking VALID berdasarkan S desc, tie-break M1 desc lalu ID asc; swap seluruh record | `src/algorithms.cpp`: `selectionSortRanking()`, `betterRanking()`, dipakai `buildRanking()`/`showRanking()` | `selftest_stage5.cpp` (empty/1/tie) PASS `ALL_STAGE5_TESTS_PASS`; menu 6 ranking tampil |
| Searching manual (Linear Search) | Cari record by ID (return node/NULL) dan by kategori substring case-insensitive (tampilkan semua) | `src/algorithms.cpp`: `linearSearchById()`, `linearSearchByIdConst()`, `linearSearchByKategori()` | `selftest_stage5.cpp` PASS; menu 7 cari ID/kategori |
| Pointer | `Node* head/next/cur`, `StackNode* top_`, param pointer/reference, `new/delete`, traversal | `src/linked_list.hpp/.cpp`, `src/stack.hpp/.cpp`, `src/algorithms.cpp` | compile clean PASS; CRUD/stack/ranking berjalan |
| Linked List manual | Singly linked list penyimpanan utama; insertFront/Back, find, update, delete, clear, traverse | `src/linked_list.hpp/.cpp` (`LinkedList`, `Node`) | `selftest.cpp` PASS `ALL_TESTS_PASS` (CRUD/empty/dup/delete pos) |
| Stack LIFO manual | Stack manual berbasis node: push/pop/peek/isEmpty/isFull/size/capacity/clear; undo tambah/ubah/hapus | `src/stack.hpp/.cpp` (`ActionStack`); `src/app_main.cpp` menu 8/9 | `selftest_stage9.cpp` PASS `ALL_STAGE9_TESTS_PASS` (overflow/underflow/LIFO/undo); smoke demo |
| Call Stack (fungsi bertingkat) | Rantai pemanggilan runtime nyata | `main()`->`runMenu()`->`handleShowRanking()`->`calculateScoresForAll()`->`calculateScores()`; dan `->showRanking()`->`buildRanking()`->`selectionSortRanking()` (`src/app_main.cpp`,`src/algorithms.cpp`) | source + build PASS + menu ranking menghasilkan output |

Catatan: tidak memakai `std::sort`, `std::find`, `std::list`, `std::stack` sebagai pengganti materi di atas.
