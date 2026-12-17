#include "m1.hpp"

#include <cassert>
#include <cmath>
#include <iostream>

static bool approx(double a, double b, double eps = 1e-9) {
    return std::fabs(a - b) <= eps;
}

int main() {
    std::cout << "[M1-T1] kategori mapping eksplisit\n";
    assert(konversiKategoriPengaduan("Administrasi").nilai == 50.0);
    assert(konversiKategoriPengaduan("Fasilitas").nilai == 60.0);
    assert(konversiKategoriPengaduan("Lingkungan").nilai == 70.0);
    assert(konversiKategoriPengaduan("Keselamatan").nilai == 100.0);
    assert(konversiKategoriPengaduan("Informasi").nilai == 25.0);

    std::cout << "[M1-T2] kategori kosong/tidak dikenal\n";
    {
        SkorHasil r = konversiKategoriPengaduan("");
        assert(r.status == KonversiStatus::DATA_INCOMPLETE);
        SkorHasil r2 = konversiKategoriPengaduan("Lainnya");
        assert(r2.status == KonversiStatus::INVALID);
    }

    std::cout << "[M1-T3] jenis layanan (ASSUMPTION mapping)\n";
    {
        SkorHasil ok = konversiJenisLayanan("Keselamatan", "KES01");
        assert(ok.status == KonversiStatus::OK && ok.nilai == 100.0);
        SkorHasil mismatch = konversiJenisLayanan("Fasilitas", "LING01");
        assert(mismatch.status == KonversiStatus::OK && mismatch.nilai == 50.0);
        SkorHasil kosong = konversiJenisLayanan("Fasilitas", "");
        assert(kosong.status == KonversiStatus::DATA_INCOMPLETE);
        SkorHasil bad = konversiJenisLayanan("Fasilitas", "XXX");
        assert(bad.status == KonversiStatus::INVALID);
    }

    std::cout << "[M1-T4] kesesuaian BENEFIT min/max/tengah/max==min\n";
    {
        SkorHasil minv = konversiKesesuaianKlasifikasi(50.0, 50.0, 100.0, true);
        assert(minv.status == KonversiStatus::OK && approx(minv.nilai, 0.0));
        SkorHasil maxv = konversiKesesuaianKlasifikasi(100.0, 50.0, 100.0, true);
        assert(maxv.status == KonversiStatus::OK && approx(maxv.nilai, 100.0));
        SkorHasil mid = konversiKesesuaianKlasifikasi(75.0, 50.0, 100.0, true);
        assert(mid.status == KonversiStatus::OK && approx(mid.nilai, 50.0));
        SkorHasil same = konversiKesesuaianKlasifikasi(80.0, 80.0, 80.0, true);
        assert(same.status == KonversiStatus::OK && approx(same.nilai, 50.0));
    }

    std::cout << "[M1-T5] kesesuaian kosong/luar rentang\n";
    {
        SkorHasil empty = konversiKesesuaianKlasifikasi(-1.0, 0.0, 100.0, false);
        assert(empty.status == KonversiStatus::DATA_INCOMPLETE);
        SkorHasil bad = konversiKesesuaianKlasifikasi(120.0, 0.0, 100.0, true);
        assert(bad.status == KonversiStatus::INVALID);
    }

    std::cout << "[M1-T6] hitung M1 bobot 50/30/20\n";
    {
        double m1 = hitungM1(100.0, 100.0, 100.0);
        assert(approx(m1, 100.0));
        double m1b = hitungM1(0.0, 0.0, 0.0);
        assert(approx(m1b, 0.0));
        // contoh manual: Keselamatan(100)*0.5 + sesuai(100)*0.3 + kesesuaian 80 pada rentang 50-100 => benefit 60 => 0.2*60=12; total 50+30+12=92
        double kes = konversiKategoriPengaduan("Keselamatan").nilai;
        double lay = konversiJenisLayanan("Keselamatan", "KES01").nilai;
        double keses = konversiKesesuaianKlasifikasi(80.0, 50.0, 100.0, true).nilai;
        double m1c = hitungM1(kes, lay, keses);
        assert(approx(m1c, 92.0));
    }

    std::cout << "ALL_M1_TESTS_PASS\n";
    return 0;
}
