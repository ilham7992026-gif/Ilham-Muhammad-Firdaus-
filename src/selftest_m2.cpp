#include "m2.hpp"

#include <cassert>
#include <cmath>
#include <iostream>

static bool approx(double a, double b, double eps = 1e-9) {
    return std::fabs(a - b) <= eps;
}

int main() {
    std::cout << "[M2-T1] keparahan ordinal 0-4\n";
    assert(approx(konversiTingkatKeparahan(0, true).nilai, 0.0));
    assert(approx(konversiTingkatKeparahan(1, true).nilai, 25.0));
    assert(approx(konversiTingkatKeparahan(2, true).nilai, 50.0));
    assert(approx(konversiTingkatKeparahan(3, true).nilai, 75.0));
    assert(approx(konversiTingkatKeparahan(4, true).nilai, 100.0));

    std::cout << "[M2-T2] keparahan kosong/luar rentang\n";
    {
        SkorHasilM2 empty = konversiTingkatKeparahan(-1, false);
        assert(empty.status == KonversiStatusM2::DATA_INCOMPLETE);
        SkorHasilM2 bad = konversiTingkatKeparahan(5, true);
        assert(bad.status == KonversiStatusM2::INVALID);
    }

    std::cout << "[M2-T3] dampak URGENCY/BENEFIT min/max/tengah/max==min\n";
    {
        SkorHasilM2 minv = konversiDampakMasyarakat(0.0, 0.0, 220.0, true);
        assert(minv.status == KonversiStatusM2::OK && approx(minv.nilai, 0.0));
        SkorHasilM2 maxv = konversiDampakMasyarakat(220.0, 0.0, 220.0, true);
        assert(maxv.status == KonversiStatusM2::OK && approx(maxv.nilai, 100.0));
        SkorHasilM2 mid = konversiDampakMasyarakat(110.0, 0.0, 220.0, true);
        assert(mid.status == KonversiStatusM2::OK && approx(mid.nilai, 50.0));
        SkorHasilM2 same = konversiDampakMasyarakat(50.0, 50.0, 50.0, true);
        assert(same.status == KonversiStatusM2::OK && approx(same.nilai, 50.0));
    }

    std::cout << "[M2-T4] dampak kosong/negatif\n";
    {
        SkorHasilM2 empty = konversiDampakMasyarakat(-1.0, 0.0, 100.0, false);
        assert(empty.status == KonversiStatusM2::DATA_INCOMPLETE);
        SkorHasilM2 bad = konversiDampakMasyarakat(-5.0, 0.0, 100.0, true);
        assert(bad.status == KonversiStatusM2::INVALID);
    }

    std::cout << "[M2-T5] urgensi ordinal 0-4 + invalid\n";
    {
        assert(approx(konversiUrgensiPenanganan(0, true).nilai, 0.0));
        assert(approx(konversiUrgensiPenanganan(4, true).nilai, 100.0));
        SkorHasilM2 empty = konversiUrgensiPenanganan(-1, false);
        assert(empty.status == KonversiStatusM2::DATA_INCOMPLETE);
        SkorHasilM2 bad = konversiUrgensiPenanganan(6, true);
        assert(bad.status == KonversiStatusM2::INVALID);
    }

    std::cout << "[M2-T6] hitung M2 bobot 40/35/25 + contoh manual\n";
    {
        assert(approx(hitungM2(100.0, 100.0, 100.0), 100.0));
        assert(approx(hitungM2(0.0, 0.0, 0.0), 0.0));
        // contoh manual: keparahan 4 => 100, dampak 110 pada 0-220 => 50, urgensi 3 => 75
        // M2 = 0.40*100 + 0.35*50 + 0.25*75 = 40 + 17.5 + 18.75 = 76.25
        double sK = konversiTingkatKeparahan(4, true).nilai;
        double sD = konversiDampakMasyarakat(110.0, 0.0, 220.0, true).nilai;
        double sU = konversiUrgensiPenanganan(3, true).nilai;
        assert(approx(hitungM2(sK, sD, sU), 76.25));
    }

    std::cout << "ALL_M2_TESTS_PASS\n";
    return 0;
}
