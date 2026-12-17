#include "algorithms.hpp"
#include "m1.hpp"
#include "m2.hpp"

#include <iomanip>
#include <iostream>

double calculateScores(Candidate& c, double minKes, double maxKes, double minDampak, double maxDampak) {
    const SkorHasil sKat = konversiKategoriPengaduan(c.kategori);
    const SkorHasil sLayanan = konversiJenisLayanan(c.kategori, c.kodeUnit);
    const SkorHasil sKesesuaian = konversiKesesuaianKlasifikasi(c.kesesuaianPersen, minKes, maxKes, c.kesesuaianPersen >= 0.0);
    c.skorM1 = hitungM1(sKat.nilai, sLayanan.nilai, sKesesuaian.nilai);

    const SkorHasilM2 sKeparahan = konversiTingkatKeparahan(c.tingkatKeparahan, c.tingkatKeparahan >= 0);
    const SkorHasilM2 sDampak = konversiDampakMasyarakat(static_cast<double>(c.dampakMasyarakat), minDampak, maxDampak, c.dampakMasyarakat >= 0);
    const SkorHasilM2 sUrgensi = konversiUrgensiPenanganan(c.urgensiPenanganan, c.urgensiPenanganan >= 0);
    c.skorM2 = hitungM2(sKeparahan.nilai, sDampak.nilai, sUrgensi.nilai);

    c.skorAkhir = 0.50 * c.skorM1 + 0.50 * c.skorM2;
    return c.skorAkhir;
}

void calculateScoresForAll(LinkedList& list) {
    // Pass 1: kumpulkan min/max dari record VALID saja (normalisasi pada dataset/skenario aktif).
    bool hasValid = false;
    double minKes = 0.0, maxKes = 0.0, minDampak = 0.0, maxDampak = 0.0;
    for (Node* cur = list.getHead(); cur != nullptr; cur = cur->next) {
        if (cur->data.statusData != "VALID") continue;
        if (!hasValid) {
            minKes = maxKes = cur->data.kesesuaianPersen;
            minDampak = maxDampak = static_cast<double>(cur->data.dampakMasyarakat);
            hasValid = true;
        } else {
            if (cur->data.kesesuaianPersen < minKes) minKes = cur->data.kesesuaianPersen;
            if (cur->data.kesesuaianPersen > maxKes) maxKes = cur->data.kesesuaianPersen;
            if (cur->data.dampakMasyarakat < minDampak) minDampak = static_cast<double>(cur->data.dampakMasyarakat);
            if (cur->data.dampakMasyarakat > maxDampak) maxDampak = static_cast<double>(cur->data.dampakMasyarakat);
        }
    }

    // Pass 2: hitung skor record VALID.
    for (Node* cur = list.getHead(); cur != nullptr; cur = cur->next) {
        if (cur->data.statusData != "VALID") {
            cur->data.skorM1 = 0.0;
            cur->data.skorM2 = 0.0;
            cur->data.skorAkhir = 0.0;
            continue;
        }
        calculateScores(cur->data, minKes, maxKes, minDampak, maxDampak);
    }
}

static bool betterRanking(const Candidate& a, const Candidate& b) {
    // Tie-break: skor akhir desc; jika sama M1 desc; jika masih sama ID asc.
    if (a.skorAkhir != b.skorAkhir) return a.skorAkhir > b.skorAkhir;
    if (a.skorM1 != b.skorM1) return a.skorM1 > b.skorM1;
    return a.id < b.id;
}

void selectionSortRanking(std::vector<Candidate>& arr) {
    // Selection Sort manual (tanpa std::sort). Tukar seluruh record.
    const std::size_t n = arr.size();
    for (std::size_t i = 0; i + 1 < n; ++i) {
        std::size_t bestIdx = i;
        for (std::size_t j = i + 1; j < n; ++j) {
            if (betterRanking(arr[j], arr[bestIdx])) {
                bestIdx = j;
            }
        }
        if (bestIdx != i) {
            Candidate temp = arr[i]; // swap seluruh record
            arr[i] = arr[bestIdx];
            arr[bestIdx] = temp;
        }
    }
}

RankingResult buildRanking(const LinkedList& list) {
    // Dipanggil oleh showRanking() (call stack: showRanking -> buildRanking -> calculateScoresForAll/calculateScores).
    RankingResult r;
    // Hitung skor pada salinan logika: kita perlu skor di node untuk tampilan;
    // gunakan const_cast tidak dilakukan; sebagai gantinya hitung via copy perhitungan pada traversal read-only dengan helper lokal.
    // Namun struktur saat ini menyimpan skor di Candidate; untuk menjaga API sederhana, kita hitung lewat fungsi non-const wrapper di level menu.
    // Di sini kita asumsikan skor sudah dihitung oleh pemanggil.
    for (const Node* cur = list.getHead(); cur != nullptr; cur = cur->next) {
        if (cur->data.statusData == "VALID") {
            r.valid.push_back(cur->data);
            ++r.totalValid;
        } else if (cur->data.statusData == "DATA_INCOMPLETE") {
            ++r.totalIncomplete;
        } else if (cur->data.statusData == "INVALID") {
            ++r.totalInvalid;
        } else {
            ++r.totalInvalid;
        }
    }
    selectionSortRanking(r.valid);
    return r;
}

void showRanking(const LinkedList& list, std::ostream& os) {
    // Call stack nyata (runtime): mainMenu/runMenu -> showRanking -> buildRanking -> selectionSortRanking
    // dan perhitungan: mainMenu/runMenu -> showRanking -> calculateScoresForAll -> calculateScores
    // (calculateScoresForAll dipanggil di sini melalui const_cast aman pada list yang dimiliki caller; lihat pemanggilan di app_main.)
    // Untuk menjaga desain: showRanking menerima list yang sudah dihitung.
    RankingResult r = buildRanking(list);
    os << "=== RANKING (VALID saja) ===\n";
    os << "VALID=" << r.totalValid
       << " | DATA_INCOMPLETE=" << r.totalIncomplete
       << " | INVALID=" << r.totalInvalid << "\n";
    if (r.valid.empty()) {
        os << "(tidak ada data VALID untuk diranking)\n";
        return;
    }
    os << std::left << std::setw(5) << "Rank"
       << std::setw(6) << "ID"
       << std::setw(14) << "Kategori"
       << std::setw(10) << "M1"
       << std::setw(10) << "M2"
       << std::setw(10) << "S"
       << "Status\n";
    for (std::size_t i = 0; i < r.valid.size(); ++i) {
        const Candidate& c = r.valid[i];
        os << std::left << std::setw(5) << (i + 1)
           << std::setw(6) << c.id
           << std::setw(14) << c.kategori
           << std::fixed << std::setprecision(2)
           << std::setw(10) << c.skorM1
           << std::setw(10) << c.skorM2
           << std::setw(10) << c.skorAkhir
           << c.statusData << "\n";
    }
    os << "Catatan: skor tampil 2 desimal; presisi internal double.\n";
}

Node* linearSearchById(LinkedList& list, int id) {
    // Linear Search manual: traversal satu per satu dari head.
    Node* cur = list.getHead();
    while (cur != nullptr) {
        if (cur->data.id == id) {
            return cur;
        }
        cur = cur->next;
    }
    return nullptr;
}

const Node* linearSearchByIdConst(const LinkedList& list, int id) {
    const Node* cur = list.getHead();
    while (cur != nullptr) {
        if (cur->data.id == id) {
            return cur;
        }
        cur = cur->next;
    }
    return nullptr;
}

static bool containsInsensitive(const std::string& haystack, const std::string& needle) {
    if (needle.empty()) return true;
    std::string h = haystack;
    std::string n = needle;
    for (char& ch : h) {
        if (ch >= 'A' && ch <= 'Z') ch = static_cast<char>(ch - 'A' + 'a');
    }
    for (char& ch : n) {
        if (ch >= 'A' && ch <= 'Z') ch = static_cast<char>(ch - 'A' + 'a');
    }
    // manual substring search (tanpa std::search tidak dilarang, tapi manual sederhana)
    if (n.size() > h.size()) return false;
    for (std::size_t i = 0; i + n.size() <= h.size(); ++i) {
        bool ok = true;
        for (std::size_t j = 0; j < n.size(); ++j) {
            if (h[i + j] != n[j]) { ok = false; break; }
        }
        if (ok) return true;
    }
    return false;
}

void linearSearchByKategori(const LinkedList& list, const std::string& keyword, std::ostream& os) {
    // Linear Search manual by atribut domain (kategori); tampilkan semua yang cocok.
    const Node* cur = list.getHead();
    bool found = false;
    while (cur != nullptr) {
        if (containsInsensitive(cur->data.kategori, keyword)) {
            printCandidate(os, cur->data);
            os << "\n";
            found = true;
        }
        cur = cur->next;
    }
    if (!found) {
        os << "Tidak ditemukan kategori yang cocok: " << keyword << "\n";
    }
}
