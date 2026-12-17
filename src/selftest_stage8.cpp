#include "algorithms.hpp"
#include "io_utils.hpp"
#include "linked_list.hpp"
#include "stack.hpp"

#include <cassert>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>

static Candidate makeC(int id, const std::string& nama, const std::string& kat, const std::string& unit,
                       double kes, int sev, int dampak, int urg, const std::string& status="VALID") {
    Candidate c = makeEmptyCandidate();
    c.id = id; c.namaPelapor = nama; c.kategori = kat; c.kodeUnit = unit;
    c.kesesuaianPersen = kes; c.tingkatKeparahan = sev; c.dampakMasyarakat = dampak; c.urgensiPenanganan = urg;
    c.statusData = status; c.dataOrigin = "SYNTHETIC"; c.seed = 42;
    return c;
}

int main() {
    std::cout << "[S8-T1] load 30 dataset + hitung + ranking only VALID\n";
    LinkedList list;
    LoadReport rep = loadCsvToList("data/dataset_synthetic.csv", list, 30);
    assert(rep.ok);
    assert(rep.loaded == 30);
    assert(list.count() == 30);
    calculateScoresForAll(list);
    RankingResult rr = buildRanking(list);
    assert(rr.totalValid == 30);
    assert(rr.totalIncomplete == 0);
    assert(rr.totalInvalid == 0);
    assert(rr.valid.size() == 30);
    for (size_t i = 1; i < rr.valid.size(); ++i) {
        bool ok = rr.valid[i-1].skorAkhir > rr.valid[i].skorAkhir ||
                  (rr.valid[i-1].skorAkhir == rr.valid[i].skorAkhir && rr.valid[i-1].skorM1 > rr.valid[i].skorM1) ||
                  (rr.valid[i-1].skorAkhir == rr.valid[i].skorAkhir && rr.valid[i-1].skorM1 == rr.valid[i].skorM1 && rr.valid[i-1].id < rr.valid[i].id);
        assert(ok);
    }

    std::cout << "[S8-T2] incomplete/invalid excluded from ranking\n";
    LinkedList list2;
    list2.insertBack(makeC(1,"A","Informasi","INF01",100,0,0,0,"VALID"));
    list2.insertBack(makeC(2,"B","Fasilitas","FAS01",-1,2,50,2,"DATA_INCOMPLETE"));
    list2.insertBack(makeC(3,"C","XKategori","FAS01",80,2,50,2,"INVALID"));
    calculateScoresForAll(list2);
    RankingResult rr2 = buildRanking(list2);
    assert(rr2.totalValid == 1);
    assert(rr2.totalIncomplete == 1);
    assert(rr2.totalInvalid == 1);
    assert(rr2.valid.size() == 1 && rr2.valid[0].id == 1);

    std::cout << "[S8-T3] save/load roundtrip\n";
    std::string err;
    bool saved = saveCsvFromList("/tmp/k08_roundtrip_s8.csv", list, err);
    assert(saved);
    LinkedList list3;
    LoadReport rep3 = loadCsvToList("/tmp/k08_roundtrip_s8.csv", list3, 30);
    assert(rep3.ok);
    assert(rep3.loaded == 30);
    assert(list3.count() == 30);
    std::remove("/tmp/k08_roundtrip_s8.csv");

    std::cout << "[S8-T4] stack history LIFO + peek/overflow\n";
    ActionStack st(2);
    assert(st.isEmpty());
    ActionItem a1 = makeAction("LAIN","A1");
    ActionItem a2 = makeAction("LAIN","A2");
    assert(st.push(a1));
    assert(st.push(a2));
    assert(st.isFull());
    ActionItem a3 = makeAction("LAIN","A3");
    assert(!st.push(a3)); // overflow
    ActionItem top;
    assert(st.peek(top) && top.description == "A2");
    ActionItem out;
    assert(st.pop(out) && out.description == "A2");
    assert(st.pop(out) && out.description == "A1");
    assert(!st.pop(out)); // underflow

    std::cout << "[S8-T5] showRanking smoke includes counts\n";
    std::ostringstream oss;
    calculateScoresForAll(list2);
    showRanking(list2, oss);
    std::string s = oss.str();
    assert(s.find("VALID=1") != std::string::npos);
    assert(s.find("DATA_INCOMPLETE=1") != std::string::npos);

    std::cout << "ALL_STAGE8_TESTS_PASS\n";
    return 0;
}
