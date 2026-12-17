#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>

struct Record {
    int id;
    std::string namaPelapor;
    std::string kategori;
    std::string kodeUnit;
    double kesesuaianPersen;
    int tingkatKeparahan;
    int dampakMasyarakat;
    int urgensiPenanganan;
    std::string statusData;
    std::string dataOrigin;
    int seed;
};

struct CategoryDef {
    std::string nama;
    std::string kodeUnit;
    int baseSeverity;
    int baseDampak;
};

static int clampInt(int v, int lo, int hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

static double clampDouble(double v, double lo, double hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

int main() {
    const int kSeed = 42;
    const int kCount = 30;
    std::mt19937 rng(kSeed);

    std::vector<CategoryDef> cats = {
        {"Administrasi", "ADM01", 1, 20},
        {"Fasilitas",    "FAS01", 2, 60},
        {"Lingkungan",   "LING01", 2, 90},
        {"Keselamatan",  "KES01", 3, 150},
        {"Informasi",    "INF01", 0, 10}
    };

    // Weighted category distribution to ensure variety and plausible mix.
    std::discrete_distribution<int> catDist({20, 25, 20, 20, 15});
    std::uniform_real_distribution<double> unitNoise(0.0, 1.0);
    std::uniform_int_distribution<int> severityNoise(-1, 1);
    std::uniform_int_distribution<int> urgencyNoise(-1, 1);
    std::uniform_int_distribution<int> dampakNoise(-25, 35);
    std::uniform_real_distribution<double> kesesuaianNoise(-12.0, 8.0);
    std::uniform_int_distribution<int> mismatchPick(0, 4);

    std::vector<Record> records;
    records.reserve(kCount);

    // Pre-planned coverage slots to guarantee category/boundary/tie-test variety.
    // Each slot: category index, force mismatch, severity override (-99 = auto), urgency override, dampak override, kesesuaian override.
    struct Slot {
        int catIdx;
        bool forceMismatch;
        int sev;
        int urg;
        int dampak;
        double kes;
    };
    std::vector<Slot> slots = {
        {4, false, 0, 0, 5,   95.0},  // Informasi, low boundary
        {0, false, 1, 1, 15,  88.0},  // Administrasi
        {1, false, 2, 2, 60,  82.0},  // Fasilitas
        {2, false, 3, 3, 120, 78.0},  // Lingkungan
        {3, false, 4, 4, 220, 90.0},  // Keselamatan, high boundary
        {3, false, 3, 4, 180, 85.0},  // Keselamatan
        {1, true,  2, 2, 55,  60.0},  // Fasilitas with mismatch (tests jenis layanan score 50)
        {2, false, 2, 2, 80,  75.0},  // Lingkungan
        {0, false, 2, 1, 30,  70.0},  // Administrasi
        {4, false, 1, 1, 12,  92.0},  // Informasi
        {1, false, 3, 3, 95,  80.0},  // Fasilitas
        {3, false, 4, 3, 200, 88.0},  // Keselamatan
        {2, true,  2, 3, 110, 55.0},  // Lingkungan mismatch
        {0, false, 0, 1, 8,   65.0},  // Administrasi low
        {1, false, 1, 2, 45,  77.0},  // Fasilitas
        {4, true,  0, 0, 3,   50.0},  // Informasi mismatch boundary-ish
        {3, false, 2, 3, 140, 83.0},  // Keselamatan
        {2, false, 1, 2, 70,  72.0},  // Lingkungan
        {0, false, 3, 2, 40,  68.0},  // Administrasi higher
        {1, false, 2, 2, 60,  82.0},  // Fasilitas (potential tie candidate with slot 2 on some fields)
        {3, false, 3, 3, 160, 86.0},  // Keselamatan
        {4, false, 1, 0, 10,  98.0},  // Informasi
        {2, false, 4, 4, 210, 74.0},  // Lingkungan severe
        {0, true,  1, 1, 18,  58.0},  // Administrasi mismatch
        {1, false, 0, 1, 25,  90.0},  // Fasilitas low
        {3, false, 4, 4, 220, 91.0},  // Keselamatan high (tie-test with slot 4 on dampak/levels)
        {2, false, 2, 1, 85,  79.0},  // Lingkungan
        {4, false, 0, 1, 0,   100.0}, // Informasi boundary (dampak 0, kesesuaian 100)
        {0, false, 2, 2, 35,  73.0},  // Administrasi
        {1, false, 3, 2, 75,  84.0}   // Fasilitas
    };

    for (int i = 0; i < kCount; ++i) {
        Record r;
        r.id = i + 1;
        r.namaPelapor = "Pelapor_" + std::to_string(i + 1); // fiktif
        r.dataOrigin = "SYNTHETIC";
        r.seed = kSeed;
        r.statusData = "VALID";

        int catIdx;
        bool mismatch = false;
        if (i < static_cast<int>(slots.size())) {
            catIdx = slots[i].catIdx;
            mismatch = slots[i].forceMismatch;
        } else {
            catIdx = catDist(rng);
            mismatch = (unitNoise(rng) < 0.12);
        }

        // Small probabilistic perturbation: occasionally shift non-fixed category choice
        // (slots already define planned coverage; we keep them stable for reproducibility).
        const CategoryDef& cat = cats[catIdx];
        r.kategori = cat.nama;

        if (mismatch) {
            int alt = mismatchPick(rng);
            if (alt == catIdx) alt = (alt + 1) % 5;
            r.kodeUnit = cats[alt].kodeUnit;
        } else {
            r.kodeUnit = cat.kodeUnit;
        }

        int sevBase = cat.baseSeverity;
        int dampakBase = cat.baseDampak;

        if (i < static_cast<int>(slots.size()) && slots[i].sev != -99) {
            r.tingkatKeparahan = slots[i].sev;
            r.urgensiPenanganan = slots[i].urg;
            r.dampakMasyarakat = slots[i].dampak;
            r.kesesuaianPersen = slots[i].kes;
        } else {
            r.tingkatKeparahan = clampInt(sevBase + severityNoise(rng), 0, 4);
            // Urgency correlated with severity plus small noise (not independent).
            r.urgensiPenanganan = clampInt(r.tingkatKeparahan + urgencyNoise(rng), 0, 4);
            // Dampak correlated with severity/category plus noise.
            int dampak = dampakBase + r.tingkatKeparahan * 18 + dampakNoise(rng);
            r.dampakMasyarakat = clampInt(dampak, 0, 500);
            // Kesesuaian: higher when matched, lower when mismatched, with noise.
            double baseKes = mismatch ? 58.0 : 84.0;
            r.kesesuaianPersen = clampDouble(baseKes + kesesuaianNoise(rng), 0.0, 100.0);
        }

        // Apply small correlated noise for planned slots too, except explicit boundary anchors.
        bool anchor = (r.id == 1 || r.id == 5 || r.id == 26 || r.id == 28);
        if (!anchor) {
            // Correlation: higher severity nudges urgency upward when below severity.
            if (r.urgensiPenanganan < r.tingkatKeparahan && unitNoise(rng) < 0.6) {
                r.urgensiPenanganan = clampInt(r.urgensiPenanganan + 1, 0, 4);
            }
            // Correlation: mismatch tends to reduce kesesuaian a bit.
            if (mismatch && r.kesesuaianPersen > 70.0) {
                r.kesesuaianPersen = clampDouble(r.kesesuaianPersen - (unitNoise(rng) * 10.0), 0.0, 100.0);
            }
            // Dampak nudged by severity (keeps relationship plausible).
            int minBySev = r.tingkatKeparahan * 5;
            if (r.dampakMasyarakat < minBySev) r.dampakMasyarakat = minBySev;
        }

        // Final safety clamps.
        r.tingkatKeparahan = clampInt(r.tingkatKeparahan, 0, 4);
        r.urgensiPenanganan = clampInt(r.urgensiPenanganan, 0, 4);
        r.dampakMasyarakat = clampInt(r.dampakMasyarakat, 0, 500);
        r.kesesuaianPersen = clampDouble(r.kesesuaianPersen, 0.0, 100.0);

        records.push_back(r);
    }

    std::ofstream out("data/dataset_synthetic.csv");
    if (!out) {
        std::cerr << "Gagal membuka data/dataset_synthetic.csv untuk tulis\n";
        return 1;
    }

    out << "id,nama_pelapor,kategori,kode_unit,kesesuaian_persen,"
           "tingkat_keparahan,dampak_masyarakat,urgensi_penanganan,"
           "status_data,data_origin,seed\n";
    out << std::fixed << std::setprecision(2);
    for (const auto& r : records) {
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
    }

    out.close();
    std::cout << "OK: generated " << records.size() << " records to data/dataset_synthetic.csv (seed=" << kSeed << ")\n";
    return 0;
}
