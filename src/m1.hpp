#ifndef M1_HPP
#define M1_HPP

#include <string>

enum class KonversiStatus { OK, DATA_INCOMPLETE, INVALID };

struct SkorHasil {
    KonversiStatus status = KonversiStatus::INVALID;
    double nilai = 0.0;
    std::string alasan;
};

bool isKategoriKnown(const std::string& kategori);
bool isKodeUnitKnown(const std::string& kodeUnit);
std::string expectedUnitForKategori(const std::string& kategori);

SkorHasil konversiKategoriPengaduan(const std::string& kategori);
SkorHasil konversiJenisLayanan(const std::string& kategori, const std::string& kodeUnit);
SkorHasil konversiKesesuaianKlasifikasi(double persen, double minV, double maxV, bool known);

double hitungM1(double skorKategori, double skorJenisLayanan, double skorKesesuaian);

#endif
