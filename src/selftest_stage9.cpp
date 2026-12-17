#include "algorithms.hpp"
#include "io_utils.hpp"
#include "linked_list.hpp"
#include "stack.hpp"

#include <cassert>
#include <cstdio>
#include <fstream>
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

static bool sameRecord(const Candidate& a, const Candidate& b) {
    return a.id == b.id && a.namaPelapor == b.namaPelapor && a.kategori == b.kategori && a.kodeUnit == b.kodeUnit &&
           a.kesesuaianPersen == b.kesesuaianPersen && a.tingkatKeparahan == b.tingkatKeparahan &&
           a.dampakMasyarakat == b.dampakMasyarakat && a.urgensiPenanganan == b.urgensiPenanganan &&
           a.statusData == b.statusData && a.dataOrigin == b.dataOrigin && a.seed == b.seed;
}

static std::vector<Candidate> toVector(const LinkedList& list) {
    std::vector<Candidate> v;
    for (const Node* cur = list.getHead(); cur != nullptr; cur = cur->next) v.push_back(cur->data);
    return v;
}

static void writeFile(const std::string& path, const std::string& content) {
    std::ofstream out(path);
    out << content;
}

int main() {
    std::cout << "[S9-T1] stack dasar: push/pop/peek/isEmpty/isFull/overflow/underflow + LIFO\n";
    ActionStack st(3);
    assert(st.isEmpty());
    assert(!st.isFull());
    assert(st.size() == 0);
    ActionItem out;
    assert(!st.pop(out)); // underflow
    assert(!st.peek(out)); // peek on empty

    ActionItem a1 = makeAction("TAMBAH", "tambah-1"); a1.hasAfter = true; a1.after = makeC(1,"A","Administrasi","ADM01",80,1,10,1);
    ActionItem a2 = makeAction("UBAH", "ubah-2");
    ActionItem a3 = makeAction("HAPUS", "hapus-3"); a3.hasBefore = true; a3.before = makeC(3,"C","Fasilitas","FAS01",70,2,20,2);
    assert(st.push(a1));
    assert(st.push(a2));
    assert(st.push(a3));
    assert(st.isFull());
    assert(st.size() == 3);
    ActionItem a4 = makeAction("LAIN", "overflow");
    assert(!st.push(a4)); // overflow
    assert(st.size() == 3);

    ActionItem top;
    assert(st.peek(top));
    assert(top.description == "hapus-3"); // LIFO top
    assert(st.size() == 3); // peek tidak menghapus

    assert(st.pop(out) && out.description == "hapus-3");
    assert(st.pop(out) && out.description == "ubah-2");
    assert(st.pop(out) && out.description == "tambah-1");
    assert(st.isEmpty());
    assert(!st.pop(out)); // underflow after empty

    std::cout << "[S9-T2] stack undo sederhana (LIFO nyata) pada linked list\n";
    LinkedList list;
    ActionStack hist(10);
    // tambah
    Candidate c1 = makeC(1,"P1","Administrasi","ADM01",80,1,10,1);
    assert(list.insertBack(c1));
    ActionItem actAdd = makeAction("TAMBAH","Tambah 1"); actAdd.hasAfter=true; actAdd.after=c1; hist.push(actAdd);
    // ubah
    Candidate before = list.findById(1)->data;
    Candidate c1b = c1; c1b.namaPelapor = "P1-ubah"; c1b.statusData = "VALID";
    assert(list.updateById(1, c1b));
    ActionItem actUpd = makeAction("UBAH","Ubah 1"); actUpd.hasBefore=true; actUpd.before=before; actUpd.hasAfter=true; actUpd.after=c1b; hist.push(actUpd);
    // hapus
    Candidate beforeDel = list.findById(1)->data;
    assert(list.deleteById(1));
    ActionItem actDel = makeAction("HAPUS","Hapus 1"); actDel.hasBefore=true; actDel.before=beforeDel; hist.push(actDel);
    assert(list.count() == 0);
    // undo hapus -> pulih
    ActionItem u; assert(hist.pop(u)); assert(u.actionType=="HAPUS");
    assert(list.insertBack(u.before));
    assert(list.count() == 1 && list.findById(1)->data.namaPelapor == "P1-ubah");
    // undo ubah -> kembali
    assert(hist.pop(u)); assert(u.actionType=="UBAH");
    assert(list.updateById(1, u.before));
    assert(list.findById(1)->data.namaPelapor == "P1");
    // undo tambah -> hapus
    assert(hist.pop(u)); assert(u.actionType=="TAMBAH");
    assert(list.deleteById(u.after.id));
    assert(list.count() == 0);

    std::cout << "[S9-T3] save/load roundtrip + bandingkan record\n";
    LinkedList src;
    LoadReport rep = loadCsvToList("data/dataset_synthetic.csv", src, 30);
    assert(rep.ok && rep.loaded == 30);
    const std::string roundPath = "/tmp/k08_roundtrip_s9.csv";
    std::string err;
    assert(saveCsvFromList(roundPath, src, err));
    LinkedList dst;
    LoadReport rep2 = loadCsvToList(roundPath, dst, 30);
    assert(rep2.ok && rep2.loaded == 30);
    auto v1 = toVector(src);
    auto v2 = toVector(dst);
    assert(v1.size() == v2.size());
    for (size_t i = 0; i < v1.size(); ++i) {
        assert(sameRecord(v1[i], v2[i]));
    }
    std::remove(roundPath.c_str());

    std::cout << "[S9-T4] load transactional: file rusak tidak mengganti data aktif\n";
    LinkedList active;
    LoadReport r0 = loadCsvToList("data/dataset_synthetic.csv", active, 30);
    assert(r0.ok && active.count() == 30);
    size_t beforeCount = active.count();
    int beforeFirstId = active.getHead()->data.id;

    const std::string badPath = "/tmp/k08_bad.csv";
    writeFile(badPath,
        "id,nama_pelapor,kategori,kode_unit,kesesuaian_persen,tingkat_keparahan,dampak_masyarakat,urgensi_penanganan,status_data,data_origin,seed\n"
        "1,Pelapor_X,Administrasi,ADM01,80.00,1,10,1,VALID,SYNTHETIC,42\n"
        "2,Pelapor_Y,Administrasi,ADM01,not_a_number,1,10,1,VALID,SYNTHETIC,42\n"); // rusak
    LoadReport rBad = loadCsvToList(badPath, active, 0);
    assert(!rBad.ok);
    assert(active.count() == beforeCount); // tidak berubah
    assert(active.getHead()->data.id == beforeFirstId);
    std::remove(badPath.c_str());

    std::cout << "[S9-T5] file tidak ditemukan / kosong / header salah\n";
    LinkedList lnf;
    LoadReport rnf = loadCsvToList("/tmp/does_not_exist_k08.csv", lnf, 0);
    assert(!rnf.ok);
    assert(lnf.count() == 0);

    const std::string emptyPath = "/tmp/k08_empty.csv";
    writeFile(emptyPath, "");
    LinkedList le;
    LoadReport re = loadCsvToList(emptyPath, le, 0);
    assert(!re.ok);
    assert(le.count() == 0);
    std::remove(emptyPath.c_str());

    const std::string badHeader = "/tmp/k08_badheader.csv";
    writeFile(badHeader, "id,nama\n1,A\n");
    LinkedList lh;
    LoadReport rh = loadCsvToList(badHeader, lh, 0);
    assert(!rh.ok);
    assert(lh.count() == 0);
    std::remove(badHeader.c_str());

    std::cout << "[S9-T6] field kurang / ID duplikat / invalid ditolak (transactional)\n";
    const std::string missPath = "/tmp/k08_missing.csv";
    writeFile(missPath,
        "id,nama_pelapor,kategori,kode_unit,kesesuaian_persen,tingkat_keparahan,dampak_masyarakat,urgensi_penanganan,status_data,data_origin,seed\n"
        "1,Pelapor_X,Administrasi,ADM01,80.00,1,10,1,VALID,SYNTHETIC\n"); // field kurang
    LinkedList lm; LoadReport rm = loadCsvToList(missPath, lm, 0);
    assert(!rm.ok); assert(lm.count() == 0);
    std::remove(missPath.c_str());

    const std::string dupPath = "/tmp/k08_dup.csv";
    writeFile(dupPath,
        "id,nama_pelapor,kategori,kode_unit,kesesuaian_persen,tingkat_keparahan,dampak_masyarakat,urgensi_penanganan,status_data,data_origin,seed\n"
        "1,Pelapor_X,Administrasi,ADM01,80.00,1,10,1,VALID,SYNTHETIC,42\n"
        "1,Pelapor_Dup,Administrasi,ADM01,80.00,1,10,1,VALID,SYNTHETIC,42\n");
    LinkedList ld; LoadReport rd = loadCsvToList(dupPath, ld, 0);
    assert(!rd.ok); assert(ld.count() == 0);
    std::remove(dupPath.c_str());

    const std::string invPath = "/tmp/k08_invalid.csv";
    writeFile(invPath,
        "id,nama_pelapor,kategori,kode_unit,kesesuaian_persen,tingkat_keparahan,dampak_masyarakat,urgensi_penanganan,status_data,data_origin,seed\n"
        "1,Pelapor_X,Administrasi,ADM01,150.00,1,10,1,VALID,SYNTHETIC,42\n"); // out of range
    LinkedList li; LoadReport ri = loadCsvToList(invPath, li, 0);
    assert(!ri.ok); assert(li.count() == 0);
    std::remove(invPath.c_str());

    std::cout << "[S9-T7] save error handling (path invalid)\n";
    LinkedList ls;
    ls.insertBack(makeC(1,"A","Informasi","INF01",90,0,1,0));
    std::string saveErr;
    bool okSave = saveCsvFromList("/no/such/dir/k08.csv", ls, saveErr);
    assert(!okSave);
    assert(!saveErr.empty());

    std::cout << "ALL_STAGE9_TESTS_PASS\n";
    return 0;
}
