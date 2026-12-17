#ifndef M2_HPP
#define M2_HPP

#include <string>

enum class KonversiStatusM2 { OK, DATA_INCOMPLETE, INVALID };

struct SkorHasilM2 {
    KonversiStatusM2 status = KonversiStatusM2::INVALID;
    double nilai = 0.0;
    std::string alasan;
};

SkorHasilM2 konversiTingkatKeparahan(int level, bool known);
SkorHasilM2 konversiDampakMasyarakat(double jumlah, double minV, double maxV, bool known);
SkorHasilM2 konversiUrgensiPenanganan(int level, bool known);
double hitungM2(double skorKeparahan, double skorDampak, double skorUrgensi);

#endif
