#include "io_utils.hpp"
#include "linked_list.hpp"

#include <cassert>
#include <fstream>
#include <iostream>
#include <sstream>

static Candidate makeC(int id, const std::string& nama, const std::string& kat, const std::string& unit) {
    Candidate c = makeEmptyCandidate();
    c.id = id;
    c.namaPelapor = nama;
    c.kategori = kat;
    c.kodeUnit = unit;
    c.kesesuaianPersen = 80.0;
    c.tingkatKeparahan = 2;
    c.dampakMasyarakat = 50;
    c.urgensiPenanganan = 2;
    c.statusData = "VALID";
    c.dataOrigin = "SYNTHETIC";
    c.seed = 42;
    return c;
}

static int run() {
    LinkedList list;
    std::cout << "[T1] empty list\n";
    assert(list.isEmpty());
    assert(list.count() == 0);
    assert(list.findById(1) == nullptr);
    assert(list.deleteById(1) == false);

    std::cout << "[T2] insert one\n";
    assert(list.insertBack(makeC(10, "A", "Administrasi", "ADM01")) == true);
    assert(list.count() == 1);
    assert(list.findById(10) != nullptr);

    std::cout << "[T3] duplicate id rejected\n";
    assert(list.insertBack(makeC(10, "B", "Administrasi", "ADM01")) == false);
    assert(list.count() == 1);

    std::cout << "[T4] insert many\n";
    assert(list.insertBack(makeC(20, "B", "Fasilitas", "FAS01")) == true);
    assert(list.insertFront(makeC(5, "C", "Lingkungan", "LING01")) == true);
    assert(list.count() == 3);

    std::cout << "[T5] update existing + not found\n";
    Candidate upd = makeC(20, "B-upd", "Fasilitas", "FAS01");
    upd.kesesuaianPersen = 99.0;
    assert(list.updateById(20, upd) == true);
    assert(list.findById(20)->data.namaPelapor == "B-upd");
    assert(list.updateById(999, upd) == false);

    std::cout << "[T6] delete middle/head/tail\n";
    assert(list.deleteById(20) == true); // middle/tail in current shape
    assert(list.count() == 2);
    assert(list.deleteById(5) == true);  // head
    assert(list.count() == 1);
    assert(list.deleteById(10) == true); // last
    assert(list.count() == 0);
    assert(list.isEmpty());

    std::cout << "[T7] delete all positions on fresh list\n";
    list.insertBack(makeC(1, "A", "Informasi", "INF01"));
    list.insertBack(makeC(2, "B", "Informasi", "INF01"));
    list.insertBack(makeC(3, "C", "Informasi", "INF01"));
    assert(list.deleteById(1) == true); // head
    assert(list.deleteById(3) == true); // tail
    assert(list.deleteById(2) == true); // last remaining
    assert(list.isEmpty());

    std::cout << "[T8] load CSV valid 30\n";
    LinkedList fromCsv;
    LoadReport rep = loadCsvToList("data/dataset_synthetic.csv", fromCsv, 30);
    std::cout << "  loaded=" << rep.loaded << " skipped=" << rep.skipped << " totalRows=" << rep.totalRows << "\n";
    for (const auto& e : rep.errors) std::cout << "  err: " << e << "\n";
    assert(rep.loaded == 30);
    assert(rep.skipped == 0);
    assert(fromCsv.count() == 30);
    assert(fromCsv.findById(1) != nullptr);
    assert(fromCsv.findById(30) != nullptr);

    std::cout << "[T9] bad row => transactional load fails, no partial insert\n";
    const std::string badPath = "/tmp/bad_k08.csv";
    {
        std::ofstream out(badPath);
        out << "id,nama_pelapor,kategori,kode_unit,kesesuaian_persen,tingkat_keparahan,dampak_masyarakat,urgensi_penanganan,status_data,data_origin,seed\n";
        out << "1,Pelapor_X,Administrasi,ADM01,80.00,1,10,1,VALID,SYNTHETIC,42\n";
        out << "2,Pelapor_Y,Administrasi,ADM01,not_a_number,1,10,1,VALID,SYNTHETIC,42\n"; // bad
        out << "3,Pelapor_Z,Fasilitas,FAS01,70.00,2,20,2,VALID,SYNTHETIC,42\n";
    }
    LinkedList badList;
    LoadReport badRep = loadCsvToList(badPath, badList, 0);
    std::cout << "  loaded=" << badRep.loaded << " skipped=" << badRep.skipped << " totalRows=" << badRep.totalRows << " ok=" << badRep.ok << "\n";
    for (const auto& e : badRep.errors) std::cout << "  err: " << e << "\n";
    assert(badRep.ok == false);
    assert(badRep.skipped >= 1);
    assert(badList.count() == 0); // transactional: no partial commit

    std::cout << "[T10] duplicate ID in file rejected (transactional)\n";
    const std::string dupPath = "/tmp/dup_k08.csv";
    {
        std::ofstream out(dupPath);
        out << "id,nama_pelapor,kategori,kode_unit,kesesuaian_persen,tingkat_keparahan,dampak_masyarakat,urgensi_penanganan,status_data,data_origin,seed\n";
        out << "1,Pelapor_X,Administrasi,ADM01,80.00,1,10,1,VALID,SYNTHETIC,42\n";
        out << "1,Pelapor_Dup,Administrasi,ADM01,80.00,1,10,1,VALID,SYNTHETIC,42\n";
    }
    LinkedList dupList;
    LoadReport dupRep = loadCsvToList(dupPath, dupList, 0);
    assert(dupRep.ok == false);
    assert(dupRep.skipped >= 1);
    assert(dupList.count() == 0);

    std::cout << "ALL_TESTS_PASS\n";
    return 0;
}

int main() {
    try {
        return run();
    } catch (const std::exception& ex) {
        std::cerr << "EXCEPTION: " << ex.what() << "\n";
        return 1;
    }
}
