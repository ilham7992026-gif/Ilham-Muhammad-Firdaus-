#include "io_utils.hpp"

#include <cctype>
#include <fstream>
#include <iomanip>
#include <sstream>

std::string trim(const std::string& s) {
    std::size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) {
        ++start;
    }
    std::size_t end = s.size();
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) {
        --end;
    }
    return s.substr(start, end - start);
}

bool parseIntStrict(const std::string& s, int& out) {
    std::string t = trim(s);
    if (t.empty()) return false;
    char* endPtr = nullptr;
    long val = std::strtol(t.c_str(), &endPtr, 10);
    if (endPtr == t.c_str() || *endPtr != '\0') return false;
    out = static_cast<int>(val);
    return true;
}

bool parseDoubleStrict(const std::string& s, double& out) {
    std::string t = trim(s);
    if (t.empty()) return false;
    char* endPtr = nullptr;
    double val = std::strtod(t.c_str(), &endPtr);
    if (endPtr == t.c_str() || *endPtr != '\0') return false;
    out = val;
    return true;
}

std::vector<std::string> splitCsvLine(const std::string& line) {
    std::vector<std::string> cols;
    std::string cur;
    for (char ch : line) {
        if (ch == ',') {
            cols.push_back(cur);
            cur.clear();
        } else {
            cur.push_back(ch);
        }
    }
    cols.push_back(cur);
    return cols;
}

Candidate makeEmptyCandidate() {
    Candidate c;
    c.id = 0;
    c.kesesuaianPersen = -1.0;
    c.tingkatKeparahan = -1;
    c.dampakMasyarakat = -1;
    c.urgensiPenanganan = -1;
    c.statusData = "DATA_INCOMPLETE";
    c.dataOrigin = "SYNTHETIC";
    c.seed = 42;
    return c;
}

static bool isKnownKategori(const std::string& k) {
    return k == "Administrasi" || k == "Fasilitas" || k == "Lingkungan" ||
           k == "Keselamatan" || k == "Informasi";
}

static bool isKnownUnit(const std::string& u) {
    return u == "ADM01" || u == "FAS01" || u == "LING01" || u == "KES01" || u == "INF01";
}

bool validateAndNormalize(Candidate& c, std::string& reason) {
    reason.clear();
    c.namaPelapor = trim(c.namaPelapor);
    c.kategori = trim(c.kategori);
    c.kodeUnit = trim(c.kodeUnit);
    c.statusData = trim(c.statusData);
    c.dataOrigin = trim(c.dataOrigin);

    const bool missing = (c.id <= 0 || c.namaPelapor.empty() || c.kategori.empty() ||
                          c.kodeUnit.empty() || c.kesesuaianPersen < 0.0 ||
                          c.tingkatKeparahan < 0 || c.dampakMasyarakat < 0 ||
                          c.urgensiPenanganan < 0);
    if (missing) {
        c.statusData = "DATA_INCOMPLETE";
        reason = "field wajib kosong/tidak diketahui";
        return true;
    }

    if (!isKnownKategori(c.kategori)) {
        c.statusData = "INVALID";
        reason = "kategori tidak dikenal";
        return true;
    }
    if (!isKnownUnit(c.kodeUnit)) {
        c.statusData = "INVALID";
        reason = "kode_unit tidak dikenal";
        return true;
    }
    if (c.kesesuaianPersen < 0.0 || c.kesesuaianPersen > 100.0) {
        c.statusData = "INVALID";
        reason = "kesesuaian_persen di luar rentang";
        return true;
    }
    if (c.tingkatKeparahan < 0 || c.tingkatKeparahan > 4) {
        c.statusData = "INVALID";
        reason = "tingkat_keparahan di luar rentang";
        return true;
    }
    if (c.dampakMasyarakat < 0) {
        c.statusData = "INVALID";
        reason = "dampak_masyarakat negatif";
        return true;
    }
    if (c.urgensiPenanganan < 0 || c.urgensiPenanganan > 4) {
        c.statusData = "INVALID";
        reason = "urgensi_penanganan di luar rentang";
        return true;
    }

    if (c.statusData.empty()) c.statusData = "VALID";
    if (c.statusData != "VALID" && c.statusData != "DATA_INCOMPLETE" && c.statusData != "INVALID") {
        c.statusData = "INVALID";
        reason = "status_data tidak dikenal";
        return true;
    }
    if (c.statusData == "VALID") {
        reason = "ok";
    } else {
        reason = "status eksplisit: " + c.statusData;
    }
    return true;
}

bool parseCandidateRow(const std::vector<std::string>& cols, Candidate& out, std::string& reason) {
    if (cols.size() != 11) {
        reason = "jumlah kolom bukan 11";
        return false;
    }
    Candidate c = makeEmptyCandidate();

    if (!parseIntStrict(cols[0], c.id)) { reason = "id tidak valid"; return false; }
    c.namaPelapor = trim(cols[1]);
    c.kategori = trim(cols[2]);
    c.kodeUnit = trim(cols[3]);

    std::string kes = trim(cols[4]);
    std::string sev = trim(cols[5]);
    std::string dampak = trim(cols[6]);
    std::string urg = trim(cols[7]);

    if (kes.empty()) {
        c.kesesuaianPersen = -1.0;
    } else if (!parseDoubleStrict(kes, c.kesesuaianPersen)) {
        reason = "kesesuaian_persen tidak valid";
        return false;
    }

    if (sev.empty()) {
        c.tingkatKeparahan = -1;
    } else if (!parseIntStrict(sev, c.tingkatKeparahan)) {
        reason = "tingkat_keparahan tidak valid";
        return false;
    }

    if (dampak.empty()) {
        c.dampakMasyarakat = -1;
    } else if (!parseIntStrict(dampak, c.dampakMasyarakat)) {
        reason = "dampak_masyarakat tidak valid";
        return false;
    }

    if (urg.empty()) {
        c.urgensiPenanganan = -1;
    } else if (!parseIntStrict(urg, c.urgensiPenanganan)) {
        reason = "urgensi_penanganan tidak valid";
        return false;
    }

    c.statusData = trim(cols[8]);
    c.dataOrigin = trim(cols[9]);
    if (!parseIntStrict(cols[10], c.seed)) { reason = "seed tidak valid"; return false; }

    std::string normReason;
    validateAndNormalize(c, normReason);
    out = c;
    reason = normReason;
    return true;
}

static bool isDataLineInvalidForLoad(const Candidate& c, const std::string& parseReason, std::string& why) {
    // Untuk load file: baris yang tidak bisa diparse/invalid struktur/nilai => error.
    // (Dataset utama harus VALID; incomplete/invalid di file dianggap rusak untuk load transactional.)
    if (parseReason == "ok") {
        if (c.statusData == "VALID") return false;
        why = "status_data bukan VALID (" + c.statusData + ")";
        return true;
    }
    // parseReason dapat berupa alasan validasi dari validateAndNormalize
    if (c.statusData != "VALID") {
        why = parseReason;
        return true;
    }
    return false;
}

LoadReport loadCsvToList(const std::string& path, LinkedList& list, std::size_t expectedCount) {
    LoadReport report;
    std::ifstream in(path);
    if (!in) {
        report.ok = false;
        report.errors.push_back("gagal membuka file: " + path);
        return report;
    }

    // Baca ke struktur sementara dulu (transactional): jangan sentuh list aktif.
    LinkedList temp;
    std::string line;
    int lineNo = 0;
    bool headerSeen = false;
    while (std::getline(in, line)) {
        ++lineNo;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        std::string t = trim(line);
        if (t.empty()) continue;
        if (!headerSeen) {
            headerSeen = true;
            // validasi header minimal
            const std::string expected = "id,nama_pelapor,kategori,kode_unit,kesesuaian_persen,tingkat_keparahan,dampak_masyarakat,urgensi_penanganan,status_data,data_origin,seed";
            if (t != expected) {
                report.errors.push_back("baris " + std::to_string(lineNo) + ": header CSV tidak sesuai");
            }
            continue;
        }
        ++report.totalRows;
        std::vector<std::string> cols = splitCsvLine(line);
        Candidate c;
        std::string reason;
        if (!parseCandidateRow(cols, c, reason)) {
            ++report.skipped;
            report.errors.push_back("baris " + std::to_string(lineNo) + ": " + reason + " (record tidak dimasukkan)");
            continue;
        }
        std::string why;
        if (isDataLineInvalidForLoad(c, reason, why)) {
            ++report.skipped;
            report.errors.push_back("baris " + std::to_string(lineNo) + ": " + why + " (record tidak dimasukkan)");
            continue;
        }
        if (temp.containsId(c.id)) {
            ++report.skipped;
            report.errors.push_back("baris " + std::to_string(lineNo) + ": ID duplikat " + std::to_string(c.id) + " (record tidak dimasukkan)");
            continue;
        }
        if (!temp.insertBack(c)) {
            ++report.skipped;
            report.errors.push_back("baris " + std::to_string(lineNo) + ": gagal insert (ID duplikat?)");
            continue;
        }
        ++report.loaded;
    }

    if (!headerSeen) {
        report.errors.push_back("file kosong atau header tidak ditemukan");
    }
    if (in.bad()) {
        report.errors.push_back("gagal membaca file (I/O error): " + path);
    }
    if (expectedCount > 0 && temp.count() != expectedCount) {
        report.errors.push_back("jumlah record termuat=" + std::to_string(temp.count()) +
                                " (ekspektasi " + std::to_string(expectedCount) + ")");
    }

    // Commit hanya jika tidak ada error sama sekali.
    report.ok = report.errors.empty();
    if (report.ok) {
        list.clear();
        // pindahkan node demi node (copy insert) dari temp ke list aktif
        for (const Node* cur = temp.getHead(); cur != nullptr; cur = cur->next) {
            list.insertBack(cur->data);
        }
    }
    // jika gagal: list aktif tidak diubah
    return report;
}

std::string statusReason(const Candidate& c) {
    Candidate tmp = c;
    if (tmp.id <= 0) return "id tidak valid";
    if (trim(tmp.namaPelapor).empty() || trim(tmp.kategori).empty() || trim(tmp.kodeUnit).empty() ||
        tmp.kesesuaianPersen < 0.0 || tmp.tingkatKeparahan < 0 || tmp.dampakMasyarakat < 0 || tmp.urgensiPenanganan < 0) {
        return "field wajib kosong/tidak diketahui";
    }
    if (!(tmp.kategori == "Administrasi" || tmp.kategori == "Fasilitas" || tmp.kategori == "Lingkungan" ||
          tmp.kategori == "Keselamatan" || tmp.kategori == "Informasi")) return "kategori tidak dikenal";
    if (!(tmp.kodeUnit == "ADM01" || tmp.kodeUnit == "FAS01" || tmp.kodeUnit == "LING01" || tmp.kodeUnit == "KES01" || tmp.kodeUnit == "INF01"))
        return "kode_unit tidak dikenal";
    if (tmp.kesesuaianPersen < 0.0 || tmp.kesesuaianPersen > 100.0) return "kesesuaian_persen di luar rentang";
    if (tmp.tingkatKeparahan < 0 || tmp.tingkatKeparahan > 4) return "tingkat_keparahan di luar rentang";
    if (tmp.dampakMasyarakat < 0) return "dampak_masyarakat negatif";
    if (tmp.urgensiPenanganan < 0 || tmp.urgensiPenanganan > 4) return "urgensi_penanganan di luar rentang";
    if (tmp.statusData == "VALID") return "ok";
    return "status eksplisit: " + tmp.statusData;
}

bool saveCsvFromList(const std::string& path, const LinkedList& list, std::string& err) {
    std::ofstream out(path);
    if (!out) {
        err = "gagal membuka file untuk tulis: " + path;
        return false;
    }
    out << "id,nama_pelapor,kategori,kode_unit,kesesuaian_persen,"
           "tingkat_keparahan,dampak_masyarakat,urgensi_penanganan,"
           "status_data,data_origin,seed\n";
    out << std::fixed << std::setprecision(2);
    for (const Node* cur = list.getHead(); cur != nullptr; cur = cur->next) {
        const Candidate& r = cur->data;
        out << r.id << ','
            << r.namaPelapor << ','
            << r.kategori << ','
            << r.kodeUnit << ','
            << r.kesesuaianPersen << ','
            << r.tingkatKeparahan << ','
            << r.dampakMasyarakat << ','
            << r.urgensiPenanganan << ','
            << r.statusData << ','
            << r.dataOrigin << ','
            << r.seed << '\n';
        if (!out.good()) {
            err = "gagal menulis data ke file: " + path;
            return false;
        }
    }
    out.flush();
    if (!out.good()) {
        err = "gagal flush file: " + path;
        return false;
    }
    err.clear();
    return true;
}
