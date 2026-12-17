#include "algorithms.hpp"
#include "io_utils.hpp"
#include "linked_list.hpp"

#include <cassert>
#include <iostream>
#include <sstream>
#include <vector>

static Candidate makeC(int id, const std::string& nama, const std::string& kat, const std::string& unit,
                       double kes, int sev, int dampak, int urg, const std::string& status="VALID") {
    Candidate c = makeEmptyCandidate();
    c.id = id; c.namaPelapor = nama; c.kategori = kat; c.kodeUnit = unit;
    c.kesesuaianPersen = kes; c.tingkatKeparahan = sev; c.dampakMasyarakat = dampak; c.urgensiPenanganan = urg;
    c.statusData = status; c.dataOrigin = "SYNTHETIC"; c.seed = 42;
    return c;
}

int main() {
    std::cout << "[S5-T1] selection sort empty\n";
    std::vector<Candidate> empty;
    selectionSortRanking(empty);
    assert(empty.empty());

    std::cout << "[S5-T2] selection sort single\n";
    std::vector<Candidate> one = {makeC(1,"A","Informasi","INF01",90,0,5,0)};
    one[0].skorAkhir = 10; one[0].skorM1 = 10;
    selectionSortRanking(one);
    assert(one.size()==1 && one[0].id==1);

    std::cout << "[S5-T3] selection sort reverse + tie-break\n";
    std::vector<Candidate> arr;
    Candidate a = makeC(3,"A","Informasi","INF01",80,1,10,1); a.skorAkhir=50; a.skorM1=40;
    Candidate b = makeC(2,"B","Fasilitas","FAS01",80,2,20,2); b.skorAkhir=70; b.skorM1=60;
    Candidate c = makeC(1,"C","Lingkungan","LING01",80,3,30,3); c.skorAkhir=70; c.skorM1=55; // tie S with b, lower M1
    Candidate d = makeC(4,"D","Administrasi","ADM01",80,1,10,1); d.skorAkhir=70; d.skorM1=55; // tie S,M1 with c, higher ID
    arr.push_back(a); // 50
    arr.push_back(b); // 70,60
    arr.push_back(c); // 70,55 id1
    arr.push_back(d); // 70,55 id4
    selectionSortRanking(arr);
    assert(arr[0].id==2); // S 70 M1 60
    assert(arr[1].id==1); // S 70 M1 55 ID smaller
    assert(arr[2].id==4); // S 70 M1 55 ID larger
    assert(arr[3].id==3); // S 50

    std::cout << "[S5-T4] linear search by ID found/not found\n";
    LinkedList list;
    list.insertBack(makeC(10,"A","Administrasi","ADM01",80,1,10,1));
    list.insertBack(makeC(20,"B","Fasilitas","FAS01",80,2,20,2));
    Node* f = linearSearchById(list, 20);
    assert(f != nullptr && f->data.id == 20);
    Node* nf = linearSearchById(list, 999);
    assert(nf == nullptr);

    std::cout << "[S5-T5] linear search by kategori\n";
    std::ostringstream oss;
    linearSearchByKategori(list, "fasil", oss);
    std::string out = oss.str();
    assert(out.find("Fasilitas") != std::string::npos);
    assert(out.find("Administrasi") == std::string::npos);
    std::ostringstream oss2;
    linearSearchByKategori(list, "XYZ", oss2);
    assert(oss2.str().find("Tidak ditemukan") != std::string::npos);

    std::cout << "[S5-T6] buildRanking skips non-VALID and sorts\n";
    LinkedList list2;
    list2.insertBack(makeC(1,"A","Informasi","INF01",100,0,0,0,"VALID"));
    list2.insertBack(makeC(2,"B","Keselamatan","KES01",90,4,220,4,"VALID"));
    list2.insertBack(makeC(3,"C","Fasilitas","FAS01",80,2,50,2,"DATA_INCOMPLETE"));
    list2.insertBack(makeC(4,"D","Administrasi","ADM01",50,1,10,1,"INVALID"));
    calculateScoresForAll(list2);
    RankingResult rr = buildRanking(list2);
    assert(rr.totalValid == 2);
    assert(rr.totalIncomplete == 1);
    assert(rr.totalInvalid == 1);
    assert(rr.valid.size() == 2);
    assert(rr.valid[0].skorAkhir >= rr.valid[1].skorAkhir);

    std::cout << "[S5-T7] call stack demo path (smoke)\n";
    std::ostringstream oss3;
    calculateScoresForAll(list2);
    showRanking(list2, oss3);
    assert(oss3.str().find("RANKING (VALID saja)") != std::string::npos);

    std::cout << "ALL_STAGE5_TESTS_PASS\n";
    return 0;
}
