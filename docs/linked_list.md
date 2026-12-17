# Tahap 4 — Pointer, Linked List Manual, CRUD (K08)

## Struktur
- `Candidate` (`src/linked_list.hpp`): menyimpan field pengaduan + status + skor.
- `Node`: `Candidate data; Node* next;` (singly linked list manual).
- `LinkedList`: menyimpan `Node* head_` (pointer ke node pertama).

## Pointer & memori (konsep)
- `head_ == nullptr` berarti list kosong.
- Node baru dialokasikan dengan `new Node(c)`; pointer `next` menghubungkan node (alamat node berikutnya secara konseptual).
- Traversal memakai pointer berjalan: `Node* cur = head_; while (cur != nullptr) { ... cur = cur->next; }`
- Insert back: jika kosong `head_ = node`; jika tidak, telusuri sampai `cur->next == nullptr` lalu sambung.
- Delete: simpan `prev` dan `cur`; putuskan rantai (`prev->next = cur->next` atau `head_ = cur->next`) lalu `delete cur; cur=nullptr;`.
- `clear()`/destructor menghapus semua node (loop `delete`) untuk mencegah memory leak. Tidak ada double free karena node yang dihapus tidak diakses lagi dan pointer head di-set `nullptr`.

## CRUD & validasi
- Create: `insertBack/insertFront` menolak ID duplikat (`containsId`).
- Read: `display()` traversal; `findById()` linear traversal.
- Update: `updateById()` cari node by ID, tolak jika ID baru bentrok.
- Delete: `deleteById()` menangani head/tengah/akhir/list kosong.
- Load CSV (`loadCsvToList`): parse + validasi; baris gagal parse dilaporkan dengan nomor baris dan **tidak dimasukkan** (no partial insert). Duplikat ID ditolak.

## Kompleksitas
- `insertBack` (tanpa tail): O(n) waktu, O(1) ruang tambahan.
- `insertFront`: O(1), O(1).
- `findById/containsId/update/delete`: O(n), O(1).
- `display/traverse/count/clear`: O(n), O(1).
- Ruang penyimpanan list: O(n) untuk n node.
