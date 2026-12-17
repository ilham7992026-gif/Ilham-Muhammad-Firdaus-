#include "m2.hpp"

SkorHasilM2 konversiTingkatKeparahan(int level, bool known) {
    // Bobot 40%. URGENCY ordinal level 0-4: 0,25,50,75,100.
    SkorHasilM2 r;
    if (!known) {
        r.status = KonversiStatusM2::DATA_INCOMPLETE;
        r.alasan = "tingkat_keparahan kosong/tidak diketahui";
        return r;
    }
    if (level < 0 || level > 4) {
        r.status = KonversiStatusM2::INVALID;
        r.alasan = "tingkat_keparahan di luar rentang 0-4";
        return r;
    }
    r.status = KonversiStatusM2::OK;
    r.nilai = static_cast<double>(level) * 25.0;
    r.alasan = "ok";
    return r;
}

SkorHasilM2 konversiDampakMasyarakat(double jumlah, double minV, double maxV, bool known) {
    // Bobot 35%. URGENCY/BENEFIT: jumlah terdampak lebih besar => skor lebih tinggi.
    // score = 100*(x-min)/(max-min), max==min => 50.
    SkorHasilM2 r;
    if (!known) {
        r.status = KonversiStatusM2::DATA_INCOMPLETE;
        r.alasan = "dampak_masyarakat kosong/tidak diketahui";
        return r;
    }
    if (jumlah < 0.0) {
        r.status = KonversiStatusM2::INVALID;
        r.alasan = "dampak_masyarakat negatif";
        return r;
    }
    r.status = KonversiStatusM2::OK;
    if (maxV == minV) {
        r.nilai = 50.0;
        r.alasan = "max==min => skor 50";
    } else {
        r.nilai = 100.0 * (jumlah - minV) / (maxV - minV);
        r.alasan = "urgency/benefit";
    }
    return r;
}

SkorHasilM2 konversiUrgensiPenanganan(int level, bool known) {
    // Bobot 25%. URGENCY ordinal level 0-4: 0,25,50,75,100.
    SkorHasilM2 r;
    if (!known) {
        r.status = KonversiStatusM2::DATA_INCOMPLETE;
        r.alasan = "urgensi_penanganan kosong/tidak diketahui";
        return r;
    }
    if (level < 0 || level > 4) {
        r.status = KonversiStatusM2::INVALID;
        r.alasan = "urgensi_penanganan di luar rentang 0-4";
        return r;
    }
    r.status = KonversiStatusM2::OK;
    r.nilai = static_cast<double>(level) * 25.0;
    r.alasan = "ok";
    return r;
}

double hitungM2(double skorKeparahan, double skorDampak, double skorUrgensi) {
    // Total bobot 100%: 40 + 35 + 25.
    return 0.40 * skorKeparahan + 0.35 * skorDampak + 0.25 * skorUrgensi;
}
