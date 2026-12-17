#include "m1.hpp"

static std::string trimCopy(const std::string& s) {
    std::size_t a = 0;
    while (a < s.size() && (s[a] == ' ' || s[a] == '\t' || s[a] == '\r' || s[a] == '\n')) ++a;
    std::size_t b = s.size();
    while (b > a && (s[b - 1] == ' ' || s[b - 1] == '\t' || s[b - 1] == '\r' || s[b - 1] == '\n')) --b;
    return s.substr(a, b - a);
}

bool isKategoriKnown(const std::string& kategori) {
    const std::string k = trimCopy(kategori);
    return k == "Administrasi" || k == "Fasilitas" || k == "Lingkungan" ||
           k == "Keselamatan" || k == "Informasi";
}

bool isKodeUnitKnown(const std::string& kodeUnit) {
    const std::string u = trimCopy(kodeUnit);
    return u == "ADM01" || u == "FAS01" || u == "LING01" || u == "KES01" || u == "INF01";
}

std::string expectedUnitForKategori(const std::string& kategori) {
    const std::string k = trimCopy(kategori);
    if (k == "Administrasi") return "ADM01";
    if (k == "Fasilitas") return "FAS01";
    if (k == "Lingkungan") return "LING01";
    if (k == "Keselamatan") return "KES01";
    if (k == "Informasi") return "INF01";
    return "";
}

SkorHasil konversiKategoriPengaduan(const std::string& kategori) {
    // Bobot 50%. CATEGORY mapping eksplisit (simulasi).
    SkorHasil r;
    const std::string k = trimCopy(kategori);
    if (k.empty()) {
        r.status = KonversiStatus::DATA_INCOMPLETE;
        r.alasan = "kategori kosong";
        return r;
    }
    if (k == "Administrasi") { r.status = KonversiStatus::OK; r.nilai = 50.0; r.alasan = "ok"; return r; }
    if (k == "Fasilitas")    { r.status = KonversiStatus::OK; r.nilai = 60.0; r.alasan = "ok"; return r; }
    if (k == "Lingkungan")   { r.status = KonversiStatus::OK; r.nilai = 70.0; r.alasan = "ok"; return r; }
    if (k == "Keselamatan")  { r.status = KonversiStatus::OK; r.nilai = 100.0; r.alasan = "ok"; return r; }
    if (k == "Informasi")    { r.status = KonversiStatus::OK; r.nilai = 25.0; r.alasan = "ok"; return r; }
    r.status = KonversiStatus::INVALID;
    r.alasan = "kategori tidak dikenal";
    return r;
}

SkorHasil konversiJenisLayanan(const std::string& kategori, const std::string& kodeUnit) {
    // Bobot 30%. ASSUMPTION: peta kategori-ke-unit eksplisit.
    // Sesuai = 100, mismatch (keduanya dikenal tapi tidak cocok) = 50, tidak dikenal = INVALID, kosong = DATA_INCOMPLETE.
    SkorHasil r;
    const std::string k = trimCopy(kategori);
    const std::string u = trimCopy(kodeUnit);
    if (k.empty() || u.empty()) {
        r.status = KonversiStatus::DATA_INCOMPLETE;
        r.alasan = "kategori/kode_unit kosong";
        return r;
    }
    if (!isKategoriKnown(k) || !isKodeUnitKnown(u)) {
        r.status = KonversiStatus::INVALID;
        r.alasan = "kategori/kode_unit tidak dikenal";
        return r;
    }
    r.status = KonversiStatus::OK;
    r.nilai = (u == expectedUnitForKategori(k)) ? 100.0 : 50.0;
    r.alasan = (r.nilai == 100.0) ? "sesuai peta" : "mismatch (unit valid, tidak sesuai kategori)";
    return r;
}

SkorHasil konversiKesesuaianKlasifikasi(double persen, double minV, double maxV, bool known) {
    // Bobot 20%. BENEFIT: score = 100*(x-min)/(max-min). max==min => 50.
    SkorHasil r;
    if (!known) {
        r.status = KonversiStatus::DATA_INCOMPLETE;
        r.alasan = "kesesuaian_persen kosong/tidak diketahui";
        return r;
    }
    if (persen < 0.0 || persen > 100.0) {
        r.status = KonversiStatus::INVALID;
        r.alasan = "kesesuaian_persen di luar rentang 0-100";
        return r;
    }
    r.status = KonversiStatus::OK;
    if (maxV == minV) {
        r.nilai = 50.0;
        r.alasan = "max==min => skor 50";
    } else {
        r.nilai = 100.0 * (persen - minV) / (maxV - minV);
        r.alasan = "benefit";
    }
    return r;
}

double hitungM1(double skorKategori, double skorJenisLayanan, double skorKesesuaian) {
    // Total bobot 100%: 50 + 30 + 20.
    return 0.50 * skorKategori + 0.30 * skorJenisLayanan + 0.20 * skorKesesuaian;
}
