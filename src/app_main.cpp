#include "algorithms.hpp"
#include "io_utils.hpp"
#include "linked_list.hpp"
#include "stack.hpp"

#include <iostream>
#include <string>

static void printMenu() {
    std::cout << "\n=== K08 Pengaduan & Layanan Publik ===\n";
    std::cout << "1. Tampil semua data\n";
    std::cout << "2. Tambah pengaduan\n";
    std::cout << "3. Ubah pengaduan\n";
    std::cout << "4. Hapus pengaduan\n";
    std::cout << "5. Hitung skor (M1/M2/S, VALID saja)\n";
    std::cout << "6. Ranking prioritas\n";
    std::cout << "7. Cari pengaduan\n";
    std::cout << "8. Riwayat aksi (Stack LIFO)\n";
    std::cout << "9. Undo aksi terakhir (Stack LIFO)\n";
    std::cout << "10. Simpan ke file CSV\n";
    std::cout << "11. Muat dari file CSV (transactional)\n";
    std::cout << "0. Keluar\n";
    std::cout << "Pilih: ";
}

static bool readLineSafe(const std::string& prompt, std::string& out) {
    std::cout << prompt;
    if (!std::getline(std::cin, out)) return false;
    return true;
}

static int readInt(const std::string& prompt, bool& ok) {
    ok = false;
    while (true) {
        std::string line;
        if (!readLineSafe(prompt, line)) return 0;
        int v = 0;
        if (parseIntStrict(line, v)) { ok = true; return v; }
        std::cout << "Input tidak valid. Masukkan angka bulat.\n";
    }
}

static double readDouble(const std::string& prompt, bool& ok) {
    ok = false;
    while (true) {
        std::string line;
        if (!readLineSafe(prompt, line)) return 0.0;
        double v = 0.0;
        if (parseDoubleStrict(line, v)) { ok = true; return v; }
        std::cout << "Input tidak valid. Masukkan angka.\n";
    }
}

static std::string readText(const std::string& prompt, bool& ok) {
    std::string line;
    ok = readLineSafe(prompt, line);
    if (!ok) return "";
    return trim(line);
}

static Candidate inputCandidateInteractive(int defaultId, bool askId, bool& ok) {
    Candidate c = makeEmptyCandidate();
    ok = true;
    if (askId) {
        c.id = readInt("ID (angka unik): ", ok);
        if (!ok) return c;
    } else {
        c.id = defaultId;
    }
    c.namaPelapor = readText("Nama pelapor (fiktif): ", ok); if (!ok) return c;
    c.kategori = readText("Kategori (Administrasi/Fasilitas/Lingkungan/Keselamatan/Informasi): ", ok); if (!ok) return c;
    c.kodeUnit = readText("Kode unit (ADM01/FAS01/LING01/KES01/INF01): ", ok); if (!ok) return c;
    c.kesesuaianPersen = readDouble("Kesesuaian klasifikasi (%) 0-100: ", ok); if (!ok) return c;
    c.tingkatKeparahan = readInt("Tingkat keparahan (0-4): ", ok); if (!ok) return c;
    c.dampakMasyarakat = readInt("Dampak masyarakat (jumlah terdampak >=0): ", ok); if (!ok) return c;
    c.urgensiPenanganan = readInt("Urgensi penanganan (0-4): ", ok); if (!ok) return c;
    c.dataOrigin = "SYNTHETIC";
    c.seed = 42;
    c.statusData = ""; // auto-ditentukan oleh validasi
    std::string reason;
    validateAndNormalize(c, reason);
    std::cout << "Status data: " << c.statusData << " (" << reason << ")\n";
    return c;
}

static void showLoadReport(const LoadReport& r) {
    std::cout << "Baris data diproses: " << r.totalRows
              << ", loaded: " << r.loaded
              << ", skipped: " << r.skipped << "\n";
    std::cout << "Status load: " << (r.ok ? "OK (data aktif diganti)" : "GAGAL (data aktif TIDAK diganti)") << "\n";
    for (const auto& e : r.errors) {
        std::cout << "- " << e << "\n";
    }
}

static void showAll(const LinkedList& list) {
    std::cout << "Jumlah record: " << list.count() << "\n";
    if (list.isEmpty()) {
        std::cout << "(list kosong)\n";
        return;
    }
    for (const Node* cur = list.getHead(); cur != nullptr; cur = cur->next) {
        printCandidate(std::cout, cur->data);
        std::cout << " | M1=" << (cur->data.statusData == "VALID" ? std::to_string(cur->data.skorM1) : "-")
                  << " | M2=" << (cur->data.statusData == "VALID" ? std::to_string(cur->data.skorM2) : "-")
                  << " | S=" << (cur->data.statusData == "VALID" ? std::to_string(cur->data.skorAkhir) : "-");
        if (cur->data.statusData != "VALID") {
            std::cout << " | alasan=" << statusReason(cur->data);
        }
        std::cout << "\n";
    }
}

static void showNonValid(const LinkedList& list) {
    bool any = false;
    for (const Node* cur = list.getHead(); cur != nullptr; cur = cur->next) {
        if (cur->data.statusData != "VALID") {
            if (!any) {
                std::cout << "Record tidak masuk ranking:\n";
                any = true;
            }
            std::cout << "- ID " << cur->data.id << " [" << cur->data.statusData << "] : "
                      << statusReason(cur->data) << "\n";
        }
    }
    if (!any) {
        std::cout << "Semua record VALID (tidak ada yang dikecualikan).\n";
    }
}

// Call stack nyata: main() -> runMenu() -> handleShowRanking() -> calculateScoresForAll()/showRanking() -> buildRanking() -> selectionSortRanking()
static void handleShowRanking(LinkedList& list) {
    if (list.isEmpty()) {
        std::cout << "List kosong. Muat/tambah data dulu.\n";
        return;
    }
    calculateScoresForAll(list);
    showRanking(list, std::cout);
    showNonValid(list);
}

static void handleHitungSkor(LinkedList& list) {
    if (list.isEmpty()) {
        std::cout << "List kosong. Tidak ada yang dihitung.\n";
        return;
    }
    calculateScoresForAll(list);
    int valid = 0, incomplete = 0, invalid = 0;
    for (const Node* cur = list.getHead(); cur != nullptr; cur = cur->next) {
        if (cur->data.statusData == "VALID") ++valid;
        else if (cur->data.statusData == "DATA_INCOMPLETE") ++incomplete;
        else ++invalid;
    }
    std::cout << "Skor dihitung. VALID=" << valid << ", DATA_INCOMPLETE=" << incomplete
              << ", INVALID=" << invalid << ".\n";
    std::cout << "Formula: S = 0.50*M1 + 0.50*M2 (hanya VALID yang masuk ranking).\n";
}

static void handleCari(LinkedList& list) {
    if (list.isEmpty()) {
        std::cout << "List kosong.\n";
        return;
    }
    std::cout << "Cari berdasarkan: 1. ID  2. Kategori\nPilih: ";
    std::string opt;
    if (!std::getline(std::cin, opt)) return;
    int o = 0;
    if (!parseIntStrict(opt, o)) { std::cout << "Pilihan tidak valid.\n"; return; }
    if (o == 1) {
        bool ok = false;
        int id = readInt("Masukkan ID: ", ok);
        if (!ok) return;
        Node* node = linearSearchById(list, id);
        if (node == nullptr) {
            std::cout << "ID tidak ditemukan.\n";
        } else {
            std::cout << "Ditemukan: ";
            printCandidate(std::cout, node->data);
            if (node->data.statusData == "VALID") {
                std::cout << " | M1=" << node->data.skorM1 << " M2=" << node->data.skorM2 << " S=" << node->data.skorAkhir;
            } else {
                std::cout << " | alasan=" << statusReason(node->data);
            }
            std::cout << "\n";
        }
    } else if (o == 2) {
        bool ok = false;
        std::string key = readText("Masukkan kata kunci kategori: ", ok);
        if (!ok) return;
        if (key.empty()) { std::cout << "Kata kunci kosong.\n"; return; }
        linearSearchByKategori(list, key, std::cout);
    } else {
        std::cout << "Pilihan tidak valid.\n";
    }
}

static void pushHistory(ActionStack& history, const ActionItem& item) {
    if (!history.push(item)) {
        std::cout << "[Stack] Riwayat penuh (overflow), aksi terbaru tidak disimpan.\n";
    }
}

static void handleUndo(LinkedList& list, ActionStack& history) {
    ActionItem last;
    if (!history.pop(last)) {
        std::cout << "Undo gagal: riwayat kosong (underflow).\n";
        return;
    }
    // LIFO: aksi terakhir dibatalkan duluan.
    if (last.actionType == "TAMBAH" && last.hasAfter) {
        // undo tambah = hapus record yang ditambahkan
        if (list.deleteById(last.after.id)) {
            std::cout << "Undo TAMBAH: ID " << last.after.id << " dihapus kembali.\n";
        } else {
            std::cout << "Undo TAMBAH gagal: ID " << last.after.id << " tidak ditemukan.\n";
        }
    } else if (last.actionType == "HAPUS" && last.hasBefore) {
        // undo hapus = masukkan kembali record lama
        if (!list.containsId(last.before.id) && list.insertBack(last.before)) {
            std::cout << "Undo HAPUS: ID " << last.before.id << " dipulihkan.\n";
        } else {
            std::cout << "Undo HAPUS gagal: tidak bisa memulihkan ID " << last.before.id << ".\n";
        }
    } else if (last.actionType == "UBAH" && last.hasBefore) {
        // undo ubah = kembalikan snapshot sebelum
        if (list.updateById(last.before.id, last.before)) {
            std::cout << "Undo UBAH: ID " << last.before.id << " dikembalikan ke data lama.\n";
        } else {
            std::cout << "Undo UBAH gagal: ID " << last.before.id << " tidak ditemukan.\n";
        }
    } else {
        std::cout << "Undo tidak tersedia untuk aksi: " << last.description << "\n";
    }
}

static void handleRiwayat(const ActionStack& history) {
    std::cout << "=== Riwayat aksi (LIFO, terbaru di atas) ===\n";
    std::cout << "Size=" << history.size() << " / Capacity=" << history.capacity()
              << " | kosong=" << (history.isEmpty() ? "ya" : "tidak")
              << " | penuh=" << (history.isFull() ? "ya" : "tidak") << "\n";
    ActionItem top;
    if (history.peek(top)) {
        std::cout << "Peek/top: [" << top.actionType << "] " << top.description << "\n";
    }
    history.display(std::cout);
}

static void runMenu(LinkedList& list, ActionStack& history) {
    bool running = true;
    while (running) {
        printMenu();
        std::string choiceLine;
        if (!std::getline(std::cin, choiceLine)) break;
        choiceLine = trim(choiceLine);
        if (choiceLine.empty()) { std::cout << "Input kosong.\n"; continue; }
        int choice = -1;
        if (!parseIntStrict(choiceLine, choice)) {
            std::cout << "Pilihan tidak valid.\n";
            continue;
        }
        switch (choice) {
            case 1:
                showAll(list);
                pushHistory(history, makeAction("LAIN", "Tampil semua data"));
                break;
            case 2: {
                bool ok = false;
                Candidate c = inputCandidateInteractive(0, true, ok);
                if (!ok) { running = false; break; }
                if (c.id <= 0) { std::cout << "ID harus > 0.\n"; break; }
                if (list.containsId(c.id)) { std::cout << "Gagal: ID duplikat.\n"; break; }
                if (list.insertBack(c)) {
                    std::cout << "Berhasil tambah ID " << c.id << ".\n";
                    ActionItem a = makeAction("TAMBAH", "Tambah ID " + std::to_string(c.id));
                    a.hasAfter = true; a.after = c;
                    pushHistory(history, a);
                } else {
                    std::cout << "Gagal tambah.\n";
                }
                break;
            }
            case 3: {
                if (list.isEmpty()) { std::cout << "List kosong.\n"; break; }
                bool ok = false;
                int id = readInt("Masukkan ID yang akan diubah: ", ok);
                if (!ok) { running = false; break; }
                Node* node = list.findById(id);
                if (node == nullptr) { std::cout << "ID tidak ditemukan.\n"; break; }
                Candidate before = node->data;
                std::cout << "Data lama: "; printCandidate(std::cout, before); std::cout << "\n";
                Candidate updated = inputCandidateInteractive(id, false, ok);
                if (!ok) { running = false; break; }
                updated.id = id;
                if (list.updateById(id, updated)) {
                    std::cout << "Berhasil update ID " << id << ".\n";
                    ActionItem a = makeAction("UBAH", "Ubah ID " + std::to_string(id));
                    a.hasBefore = true; a.before = before;
                    a.hasAfter = true; a.after = updated;
                    pushHistory(history, a);
                } else {
                    std::cout << "Gagal update.\n";
                }
                break;
            }
            case 4: {
                if (list.isEmpty()) { std::cout << "List kosong.\n"; break; }
                bool ok = false;
                int id = readInt("Masukkan ID yang akan dihapus: ", ok);
                if (!ok) { running = false; break; }
                Node* node = list.findById(id);
                if (node == nullptr) { std::cout << "ID tidak ditemukan.\n"; break; }
                Candidate before = node->data;
                if (list.deleteById(id)) {
                    std::cout << "Berhasil hapus ID " << id << ".\n";
                    ActionItem a = makeAction("HAPUS", "Hapus ID " + std::to_string(id));
                    a.hasBefore = true; a.before = before;
                    pushHistory(history, a);
                } else {
                    std::cout << "ID tidak ditemukan.\n";
                }
                break;
            }
            case 5:
                handleHitungSkor(list);
                pushHistory(history, makeAction("LAIN", "Hitung skor"));
                break;
            case 6:
                handleShowRanking(list);
                pushHistory(history, makeAction("LAIN", "Lihat ranking"));
                break;
            case 7:
                handleCari(list);
                pushHistory(history, makeAction("LAIN", "Cari data"));
                break;
            case 8:
                handleRiwayat(history);
                break;
            case 9:
                handleUndo(list, history);
                break;
            case 10: {
                bool ok = false;
                std::string path = readText("Path simpan [data/output_saved.csv]: ", ok);
                if (!ok) { running = false; break; }
                if (path.empty()) path = "data/output_saved.csv";
                std::string err;
                if (saveCsvFromList(path, list, err)) {
                    std::cout << "Tersimpan ke " << path << " (" << list.count() << " record).\n";
                    pushHistory(history, makeAction("LAIN", "Simpan ke " + path));
                } else {
                    std::cout << "Gagal simpan: " << err << "\n";
                }
                break;
            }
            case 11: {
                bool ok = false;
                std::string path = readText("Path muat [data/dataset_synthetic.csv]: ", ok);
                if (!ok) { running = false; break; }
                if (path.empty()) path = "data/dataset_synthetic.csv";
                // transactional: loadCsvToList hanya mengganti list jika semua valid
                std::size_t beforeCount = list.count();
                LoadReport report = loadCsvToList(path, list, 0);
                showLoadReport(report);
                if (!report.ok) {
                    std::cout << "Data aktif dipertahankan. Jumlah record tetap: " << list.count()
                              << " (sebelum load: " << beforeCount << ").\n";
                } else {
                    std::cout << "Jumlah node di list: " << list.count() << "\n";
                    pushHistory(history, makeAction("LAIN", "Muat dari " + path));
                }
                break;
            }
            case 0:
                running = false;
                break;
            default:
                std::cout << "Pilihan tidak dikenal.\n";
                break;
        }
    }
}

int main() {
    LinkedList list;
    ActionStack history(100); // fixed capacity untuk demo overflow check
    runMenu(list, history);
    std::cout << "Keluar.\n";
    return 0;
}
