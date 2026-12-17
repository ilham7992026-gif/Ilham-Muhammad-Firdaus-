# Desain — K08 Pengelolaan Pengaduan dan Layanan Publik

## 1. Acuan
- Sumber: `PROJECT_SPEC.md`, `00_README.md`, `AGENTS.md`, `01_analisis_spesifikasi.md` (K08).
- Formula: `M1 = 0.50*kategori + 0.30*jenis_layanan + 0.20*kesesuaian`; `M2 = 0.40*keparahan + 0.35*dampak + 0.25*urgensi`; `S = 0.50*M1 + 0.50*M2`.
- Data: tepat 30 record sintetis, seed default 42, reproducible. Hanya `VALID` dihitung/diranking.

## 2. IPO Keseluruhan
| Input | Proses | Output |
|---|---|---|
| Perintah menu; dataset awal (generate seed 42) / file teks | Inisialisasi linked list; load/generate 30 record | Daftar 30 record di memori |
| Data record (ID, nama pelapor fiktif, kategori, kode unit layanan, kesesuaian%, keparahan, dampak, urgensi, catatan) | Validasi field/rentang/kategori -> set status `VALID`/`DATA_INCOMPLETE`/`INVALID` | Record berstatus; pesan error/validasi |
| Record VALID | Konversi indikator ke skor 0-100 (rubrik/normalisasi min-max pada dataset sama); hitung M1,M2,S | Skor M1,M2,S (presisi internal double, tampil 2 desimal) |
| Daftar record VALID + skor | Selection Sort manual descending S (tie-breaker: ID asc) | Ranking prioritas |
| ID/kata kunci | Linear Search manual pada linked list | Record ditemukan / pesan tidak ditemukan |
| Aksi tambah/ubah/hapus | Operasi linked list + push aksi ke stack | Data berubah; riwayat undo |
| Perintah undo | Pop stack LIFO; rollback aksi | State sebelumnya dipulihkan |
| Perintah simpan/muat | Serialisasi/deserialisasi CSV/teks | File data tersimpan/termuat |

## 3. IPO Per Modul

### M1 — Klasifikasi
| Aspek | Detail |
|---|---|
| Input | `kategori_pengaduan` (kategori), `jenis_layanan` (kode unit), `kesesuaian_klasifikasi` (%), konteks dataset untuk min-max kesesuaian |
| Proses | Validasi kategori & kode unit (peta eksplisit). Skor kategori: Administrasi=50, Fasilitas=60, Lingkungan=70, Keselamatan=100, Informasi=25. Skor jenis layanan: 100 jika kode unit sesuai peta kategori; 50 jika unit valid tapi tidak sesuai kategori (mismatch terdeteksi); kategori/kode tidak dikenal => INVALID. Skor kesesuaian: BENEFIT `100*(x-min)/(max-min)`, clamp 0-100, jika max==min => 50. `M1 = 0.50*kategori + 0.30*jenis_layanan + 0.20*kesesuaian`. |
| Output | `skorM1` (double), status validasi indikator |

### M2 — Prioritas
| Aspek | Detail |
|---|---|
| Input | `tingkat_keparahan` (0-4), `dampak_masyarakat` (jumlah terdampak, integer>=0), `urgensi_penanganan` (0-4), min-max dampak dataset |
| Proses | Validasi rentang. Keparahan: 0=0,1=25,2=50,3=75,4=100. Dampak: URGENCY/BENEFIT `100*(x-min)/(max-min)`, jika max==min => 50. Urgensi: 0=0,1=25,2=50,3=75,4=100. `M2 = 0.40*keparahan + 0.35*dampak + 0.25*urgensi`. |
| Output | `skorM2` (double), status validasi indikator |

### Skor Akhir
- Input: `M1`, `M2` (keduanya valid). Proses: `S = 0.50*M1 + 0.50*M2`. Output: `S` (double), ditampilkan 2 desimal.

## 4. Peta Kategori -> Jenis Layanan (ASSUMPTION, dapat diedit)
Mapping simulasi eksplisit (bukan nilai intrinsik unit layanan). Harus disetujui sebelum generator (tahap 03).

| Kategori | Kode unit (expected) | Nama unit simulasi | Skor jika sesuai | Skor jika mismatch (unit valid) | Skor jika tidak dikenal |
|---|---|---|---:|---:|---|
| Administrasi | ADM01 | Layanan Administrasi | 100 | 50 | INVALID |
| Fasilitas | FAS01 | Layanan Fasilitas | 100 | 50 | INVALID |
| Lingkungan | LING01 | Layanan Lingkungan | 100 | 50 | INVALID |
| Keselamatan | KES01 | Layanan Keselamatan (simulasi admin) | 100 | 50 | INVALID |
| Informasi | INF01 | Layanan Informasi | 100 | 50 | INVALID |

Aturan: kategori/kode kosong => `DATA_INCOMPLETE`. Kode/kategori di luar tabel => `INVALID`. "Kesesuaian klasifikasi (%)" adalah field data (0-100) yang dinilai BENEFIT; ini berbeda dari skor mapping jenis layanan.

## 5. Struktur Data

### 5.1 `Candidate` (record pengaduan)
```cpp
struct Candidate {
    int id;                      // unik, 1..30
    std::string namaPelapor;     // fiktif
    std::string kategori;        // Administrasi/Fasilitas/Lingkungan/Keselamatan/Informasi
    std::string kodeUnit;        // ADM01/FAS01/LING01/KES01/INF01
    double kesesuaianPersen;     // 0-100, -1 jika kosong
    int tingkatKeparahan;        // 0-4, -1 jika kosong
    int dampakMasyarakat;        // >=0, -1 jika kosong
    int urgensiPenanganan;       // 0-4, -1 jika kosong
    std::string statusData;      // VALID / DATA_INCOMPLETE / INVALID
    double skorM1;               // presisi internal
    double skorM2;
    double skorAkhir;            // S
};
```
Catatan: `-1` dipakai sebagai sentinel "tidak diketahui" untuk field numerik; string kosong juga dianggap tidak diketahui.

### 5.2 `Node` (linked list manual)
```cpp
struct Node {
    Candidate data;
    Node* next;                  // pointer ke node berikutnya
};
```
- `head` bertipe `Node*` (pointer). List kosong: `head == nullptr`.
- Traversal: `Node* cur = head; while (cur != nullptr) { ... cur = cur->next; }`
- Insert: alokasi `new Node{...}`, sambung pointer.
- Delete: cari node, ubah pointer `prev->next = cur->next`, `delete cur`.

### 5.3 Stack LIFO manual (undo)
```cpp
struct Action {
    std::string type;            // "ADD","UPDATE","DELETE"
    Candidate before;            // snapshot sebelum (untuk UPDATE/DELETE)
    Candidate after;             // snapshot sesudah (untuk ADD/UPDATE)
};
struct StackNode {
    Action data;
    StackNode* next;
};
// operasi: push(top, action) O(1), pop(top) O(1), peek(top) O(1), isEmpty O(1)
```
Implementasi stack manual berbasis linked list pointer (bukan `std::stack`).

### 5.4 Struktur bantu
- Array/`std::vector<Candidate>` hanya boleh untuk salinan sementara saat sorting tampilan/ranking (bukan pengganti linked list utama). Linked list tetap struktur penyimpanan utama.

## 6. Penggunaan Pointer & Linked List
- **Pointer**: `Node* head`, `Node* cur`, `StackNode* top`; parameter fungsi pakai pointer/reference (`Node*& head`, `Candidate& c`) untuk memodifikasi data asli tanpa salin berlebihan.
- **Alokasi/dealokasi**: `new` saat tambah node, `delete` saat hapus/keluar; hindari memory leak dengan fungsi `freeList(Node*& head)`.
- **Linked list manual**: semua record aktif disimpan di singly linked list. CRUD memanipulasi pointer `next`. Tidak menggunakan `std::list`.
- **Call stack**: rantai pemanggilan fungsi (lihat bagian 8) memanfaatkan call stack runtime C++ secara alami; dipaparkan/didemokan lewat urutan panggil.

## 7. Menu Aplikasi (rencana)
1. Muat/generate dataset (30 record, seed 42)
2. Tampilkan semua data
3. Tambah pengaduan (CREATE)
4. Ubah pengaduan (UPDATE)
5. Hapus pengaduan (DELETE)
6. Cari pengaduan (Linear Search by ID / keyword)
7. Hitung skor M1/M2/S (VALID saja)
8. Tampilkan ranking (Selection Sort desc S)
9. Undo aksi terakhir (Stack LIFO)
10. Simpan data ke file
11. Muat data dari file
0. Keluar

## 8. Pseudocode

### 8.1 Main / Call Stack
```text
main()
  init(head=nullptr, top=nullptr)
  runMenu(head, top)            // call stack: main > runMenu
  freeList(head); freeStack(top)

runMenu(head, top)
  loop:
    tampilkanMenu()
    pilih = bacaInputInt()
    switch pilih:
      1: handleGenerate(head)             // > handleGenerate > generateDataset > buatCandidate
      2: handleTampil(head)               // > handleTampil > traversal
      3: handleTambah(head, top)          // > handleTambah > validasiRecord > pushStack
      4: handleUbah(head, top)            // > handleUbah > linearSearchById > validasiRecord > pushStack
      5: handleHapus(head, top)           // > handleHapus > linearSearchById > deleteNode > pushStack
      6: handleCari(head)                 // > handleCari > linearSearchById/Keyword
      7: handleHitung(head)               // > handleHitung > hitungSemua > hitungM1/hitungM2 > skorKategori/...
      8: handleRanking(head)              // > handleRanking > kumpulkanValid > selectionSortDesc > tampilRanking
      9: handleUndo(head, top)            // > handleUndo > popStack > applyRollback
      10: handleSimpan(head)              // > handleSimpan > tulisFile
      11: handleMuat(head)                // > handleMuat > bacaFile > validasiRecord
      0: break
```

### 8.2 Validasi record
```text
validasiRecord(c):
  if ada field wajib kosong/sentinel(-1)/string kosong:
    c.statusData = "DATA_INCOMPLETE"; return
  if kategori not in {Administrasi,Fasilitas,Lingkungan,Keselamatan,Informasi}:
    c.statusData = "INVALID"; return
  if kodeUnit not in {ADM01,FAS01,LING01,KES01,INF01}:
    c.statusData = "INVALID"; return
  if kesesuaianPersen < 0 or > 100: c.statusData="INVALID"; return
  if tingkatKeparahan < 0 or > 4: c.statusData="INVALID"; return
  if dampakMasyarakat < 0: c.statusData="INVALID"; return
  if urgensiPenanganan < 0 or > 4: c.statusData="INVALID"; return
  c.statusData = "VALID"
```

### 8.3 Hitung skor (hanya VALID)
```text
hitungSemua(head):
  kumpulkan min/max kesesuaian dan dampak dari record VALID saja
  for cur=head; cur!=nullptr; cur=cur->next:
    if cur.data.statusData != "VALID": skip
    cur.data.skorM1 = hitungM1(cur.data, minKes, maxKes)
    cur.data.skorM2 = hitungM2(cur.data, minDampak, maxDampak)
    cur.data.skorAkhir = 0.50*cur.data.skorM1 + 0.50*cur.data.skorM2

hitungM1(c, minKes, maxKes):
  sKategori = rubrikKategori(c.kategori)        // 25/50/60/70/100
  sLayanan  = skorJenisLayanan(c.kategori,c.kodeUnit) // 100/50/INVALID
  sKesesuaian = benefit(c.kesesuaianPersen, minKes, maxKes)
  return 0.50*sKategori + 0.30*sLayanan + 0.20*sKesesuaian

hitungM2(c, minD, maxD):
  sKeparahan = levelUrgency(c.tingkatKeparahan) // 0/25/50/75/100
  sDampak    = benefit(c.dampakMasyarakat, minD, maxD)
  sUrgensi   = levelUrgency(c.urgensiPenanganan)
  return 0.40*sKeparahan + 0.35*sDampak + 0.25*sUrgensi

benefit(x,min,max): if max==min return 50; else return 100*(x-min)/(max-min)
levelUrgency(level): return level*25
```

### 8.4 Selection Sort (ranking desc S)
```text
selectionSortDesc(arr, n):   // arr = array salinan record VALID
  for i from 0 to n-2:
    maxIdx = i
    for j from i+1 to n-1:
      if arr[j].skorAkhir > arr[maxIdx].skorAkhir
         or (arr[j].skorAkhir == arr[maxIdx].skorAkhir and arr[j].id < arr[maxIdx].id):
        maxIdx = j
    swap(arr[i], arr[maxIdx])   // swap via pointer/reference
```

### 8.5 Linear Search
```text
linearSearchById(head, targetId):
  cur = head
  while cur != nullptr:
    if cur.data.id == targetId: return cur   // pointer ke node
    cur = cur->next
  return nullptr

linearSearchByKeyword(head, key):
  cur=head; found=false
  while cur != nullptr:
    if contains(cur.data.kategori,key) or contains(cur.data.kodeUnit,key) or contains(cur.data.namaPelapor,key):
      tampilkan(cur.data); found=true
    cur = cur->next
  if not found: tampilkan "tidak ditemukan"
```

### 8.6 Stack LIFO
```text
push(top, action): node=new StackNode{action, top}; top=node    // O(1)
pop(top): if isEmpty(top) return fail; node=top; action=node.data; top=top->next; delete node; return action // O(1)
peek(top): if isEmpty(top) fail else return top.data            // O(1)
```

### 8.7 Simpan/Muat file (teks CSV sederhana)
```text
simpan(head, filename):
  buka file; jika gagal -> error
  tulis header
  for cur=head; cur!=nullptr; cur=cur->next: tulis baris CSV
  tutup file

muat(headRef, filename):
  buka file; jika gagal -> error
  freeList(headRef)
  baca header; untuk tiap baris: parse -> Candidate -> validasiRecord -> append ke list
  jika jumlah record != 30: peringatan (tetap muat, tandai di laporan)
```

## 9. Validasi & Error Handling
- Input menu non-angka/kosong: minta ulang (jangan crash).
- ID duplikat saat tambah: tolak.
- ID tidak ditemukan saat ubah/hapus/cari: pesan jelas.
- Field kosong: set `DATA_INCOMPLETE`.
- Di luar rentang/kategori tak dikenal: set `INVALID`.
- Hitung/ranking hanya memproses `VALID`; tampilkan jumlah VALID/INCOMPLETE/INVALID.
- Undo saat stack kosong: pesan "tidak ada aksi".
- File tidak bisa dibuka: pesan error, jangan ubah data memori.
- Data korup saat muat: baris bermasalah dilewati + dilaporkan, atau set INVALID sesuai kasus.
- Semua alokasi `new` berpasangan dengan `delete` saat hapus/keluar.

## 10. Aturan Ranking
- Hanya record `statusData == VALID` yang masuk kandidat ranking.
- Sebelum ranking, skor M1/M2/S dihitung ulang dari data VALID saat ini (agar min-max konsisten).
- Urut: `S` descending. Tie-breaker: `S` sama -> `M2` desc -> `M1` desc -> `id` asc.
- Record `DATA_INCOMPLETE`/`INVALID` ditampilkan terpisah sebagai "tidak masuk ranking" dengan alasan status.
- Tampilkan skor 2 desimal; simpan presisi internal double.

## 11. Flowchart Mermaid

### 11.1 Alur Utama
```mermaid
flowchart TD
    A([Mulai]) --> B[Init head=nullptr, top=nullptr]
    B --> C[Tampilkan menu]
    C --> D{Pilih menu}
    D -->|1 Generate/Muat awal| E[Generate 30 data seed 42]
    D -->|2 Tampil| F[Traversal linked list]
    D -->|3-5 CRUD| G[Tambah/Ubah/Hapus node + push stack]
    D -->|6 Cari| H[Linear search]
    D -->|7 Hitung| I[Hitung M1/M2/S VALID]
    D -->|8 Ranking| J[Selection sort desc S]
    D -->|9 Undo| K[Pop stack & rollback]
    D -->|10 Simpan| L[Tulis file]
    D -->|11 Muat file| M[Baca file & rebuild list]
    D -->|0 Keluar| N[Free list & stack]
    N --> O([Selesai])
    E --> C
    F --> C
    G --> C
    H --> C
    I --> C
    J --> C
    K --> C
    L --> C
    M --> C
```

### 11.2 Input / Validasi
```mermaid
flowchart TD
    A([Input record]) --> B{Field wajib kosong?}
    B -->|Ya| C[Set DATA_INCOMPLETE]
    B -->|Tidak| D{Kategori/kode valid?}
    D -->|Tidak| E[Set INVALID]
    D -->|Ya| F{Rentang numerik valid?}
    F -->|Tidak| E
    F -->|Ya| G[Set VALID]
    C --> H([Simpan ke node])
    E --> H
    G --> H
```

### 11.3 Hitung Skor
```mermaid
flowchart TD
    A([Mulai hitung]) --> B[Kumpulkan min/max dari record VALID]
    B --> C[cur = head]
    C --> D{cur != nullptr?}
    D -->|Tidak| Z([Selesai])
    D -->|Ya| E{status VALID?}
    E -->|Tidak| F[cur = cur->next]
    E -->|Ya| G[Hitung M1: kategori+jenis layanan+kesesuaian]
    G --> H[Hitung M2: keparahan+dampak+urgensi]
    H --> I[S = 0.50*M1 + 0.50*M2]
    I --> F
    F --> D
```

### 11.4 Sorting / Ranking
```mermaid
flowchart TD
    A([Mulai ranking]) --> B[Salin record VALID ke array]
    B --> C{n > 0?}
    C -->|Tidak| D[Tampilkan: tidak ada data VALID]
    C -->|Ya| E[Selection Sort desc S, tie-break ID asc]
    E --> F[Tampilkan tabel ranking + skor 2 desimal]
    D --> G([Selesai])
    F --> G
```

### 11.5 Searching (Linear Search)
```mermaid
flowchart TD
    A([Mulai cari]) --> B{Mode: ID / Keyword?}
    B -->|ID| C[cur=head]
    C --> D{cur != nullptr?}
    D -->|Tidak| E[Tidak ditemukan]
    D -->|Ya| F{cur.data.id == target?}
    F -->|Ya| G[Tampilkan record]
    F -->|Tidak| H[cur=cur->next]
    H --> D
    B -->|Keyword| I[cur=head, found=false]
    I --> J{cur != nullptr?}
    J -->|Tidak| K{found?}
    K -->|Tidak| E
    K -->|Ya| L([Selesai])
    J -->|Ya| M{field cocok keyword?}
    M -->|Ya| N[Tampilkan; found=true]
    M -->|Tidak| O[cur=cur->next]
    N --> O
    O --> J
    E --> L
    G --> L
```

### 11.6 Penyimpanan (Simpan/Muat)
```mermaid
flowchart TD
    A([Mulai]) --> B{Simpan atau Muat?}
    B -->|Simpan| C[Buka file tulis]
    C --> D{Berhasil buka?}
    D -->|Tidak| E[Tampilkan error]
    D -->|Ya| F[Tulis header + traversal list tulis CSV]
    F --> G[Tutup file, tampilkan sukses]
    B -->|Muat| H[Buka file baca]
    H --> I{Berhasil buka?}
    I -->|Tidak| E
    I -->|Ya| J[Free list lama]
    J --> K[Baca baris, parse, validasi, append node]
    K --> L{Ada baris error?}
    L -->|Ya| M[Laporkan baris bermasalah]
    L -->|Tidak| N[Tampilkan sukses]
    M --> N
    E --> O([Selesai])
    G --> O
    N --> O
```

## 12. Analisis Kompleksitas
| Operasi | Algoritma/Struktur | Kompleksitas Waktu | Kompleksitas Ruang | Keterangan |
|---|---|---:|---:|---|
| Selection Sort ranking | Selection Sort manual | O(n^2) | O(n) salinan array VALID | Dua loop bersarang; n = jumlah record VALID (maks 30) |
| Linear Search | Linear Search manual | O(n) | O(1) | Cek satu per satu dari head sampai ketemu/akhir |
| Traversal linked list | Iterasi pointer next | O(n) | O(1) | Kunjungi tiap node sekali |
| Push stack | Sisip di head stack | O(1) | O(1) per aksi | Tanpa pergeseran |
| Pop stack | Hapus head stack | O(1) | O(1) | Tanpa pergeseran |
| Peek stack | Baca head stack | O(1) | O(1) | Akses langsung |
| Insert/Delete linked list (setelah posisi diketahui) | Manipulasi pointer | O(1) | O(1) | Cari posisi tetap O(n) |
| Hitung skor semua | Traversal + hitung | O(n) | O(1) | Satu pass; min-max bisa dikumpulkan dalam pass terpisah O(n) |

## 13. Batasan Desain
- Tidak ada source code aplikasi pada tahap ini.
- Mapping jenis layanan adalah asumsi simulasi dan harus dikonfirmasi sebelum tahap 03.
- Normalisasi min-max hanya pada 30 record dataset/skenario aktif.
- Pengaduan keselamatan = simulasi administrasi, bukan tanggap darurat.
