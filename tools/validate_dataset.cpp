#include "src/algorithms.hpp"
#include "src/io_utils.hpp"
#include "src/linked_list.hpp"
#include "src/m1.hpp"
#include "src/m2.hpp"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <numeric>
#include <set>
#include <string>
#include <vector>

struct Stats {
    double min=0,max=0,mean=0,median=0; int n=0;
};
static Stats stats(std::vector<double> v){
    Stats s; if(v.empty()) return s; std::sort(v.begin(),v.end()); s.n=(int)v.size(); s.min=v.front(); s.max=v.back();
    double sum=0; for(double x:v) sum+=x; s.mean=sum/v.size();
    if(v.size()%2==1) s.median=v[v.size()/2]; else s.median=(v[v.size()/2-1]+v[v.size()/2])/2.0; return s;
}
static void printStats(const std::string& name, const Stats&s){
    std::cout<<name<<": n="<<s.n<<" min="<<std::fixed<<std::setprecision(2)<<s.min<<" max="<<s.max<<" mean="<<s.mean<<" median="<<s.median<<"\n";
}
int main(){
    std::cout<<"=== VALIDATOR K08 (tahap 11) ===\n";
    LinkedList list; LoadReport rep = loadCsvToList("data/dataset_synthetic.csv", list, 30);
    std::cout<<"Load: ok="<<rep.ok<<" totalRows="<<rep.totalRows<<" loaded="<<rep.loaded<<" skipped="<<rep.skipped<<" count="<<list.count()<<"\n";
    for(auto &e:rep.errors) std::cout<<" load_err: "<<e<<"\n";

    // basic checks
    std::set<int> ids; std::map<std::string,int> catFreq, statusFreq, unitFreq; int bad=0;
    std::vector<double> kes, dampak, sev, urg;
    for(const Node*cur=list.getHead();cur;cur=cur->next){
        const Candidate& c=cur->data;
        ids.insert(c.id); catFreq[c.kategori]++; statusFreq[c.statusData]++; unitFreq[c.kodeUnit]++;
        kes.push_back(c.kesesuaianPersen); dampak.push_back(c.dampakMasyarakat); sev.push_back(c.tingkatKeparahan); urg.push_back(c.urgensiPenanganan);
        // range checks
        if(c.id<1||c.id>30) { std::cout<<"BAD id "<<c.id<<"\n"; bad++; }
        if(c.kesesuaianPersen<0||c.kesesuaianPersen>100) { std::cout<<"BAD kesesuaian id "<<c.id<<"\n"; bad++; }
        if(c.tingkatKeparahan<0||c.tingkatKeparahan>4) { std::cout<<"BAD sev id "<<c.id<<"\n"; bad++; }
        if(c.urgensiPenanganan<0||c.urgensiPenanganan>4) { std::cout<<"BAD urg id "<<c.id<<"\n"; bad++; }
        if(c.dampakMasyarakat<0) { std::cout<<"BAD dampak id "<<c.id<<"\n"; bad++; }
        if(c.dataOrigin!="SYNTHETIC") { std::cout<<"BAD origin id "<<c.id<<"\n"; bad++; }
        if(c.seed!=42) { std::cout<<"BAD seed id "<<c.id<<"\n"; bad++; }
    }
    std::cout<<"unique_ids="<<ids.size()<<" bad_range_count="<<bad<<"\n";
    std::cout<<"Kategori freq:\n"; for(auto &kv:catFreq) std::cout<<"  "<<kv.first<<": "<<kv.second<<"\n";
    std::cout<<"Status freq:\n"; for(auto &kv:statusFreq) std::cout<<"  "<<kv.first<<": "<<kv.second<<"\n";
    std::cout<<"Unit freq:\n"; for(auto &kv:unitFreq) std::cout<<"  "<<kv.first<<": "<<kv.second<<"\n";

    printStats("kesesuaian_persen", stats(kes));
    printStats("dampak_masyarakat", stats(dampak));
    printStats("tingkat_keparahan", stats(sev));
    printStats("urgensi_penanganan", stats(urg));

    // relation check (synthetic, not causal)
    double sumSevKes=0,sumUrgKes=0,sumSevAll=0,sumUrgAll=0,sumDampKes=0,sumDampInfo=0; int nKes=0,nInfo=0;
    int mismatch=0, mismatchLow=0, matchHigh=0;
    for(const Node*cur=list.getHead();cur;cur=cur->next){ const Candidate&c=cur->data; bool match=( (c.kategori=="Administrasi"&&c.kodeUnit=="ADM01")||(c.kategori=="Fasilitas"&&c.kodeUnit=="FAS01")||(c.kategori=="Lingkungan"&&c.kodeUnit=="LING01")||(c.kategori=="Keselamatan"&&c.kodeUnit=="KES01")||(c.kategori=="Informasi"&&c.kodeUnit=="INF01"));
        if(!match) { mismatch++; if(c.kesesuaianPersen<=70) mismatchLow++; }
        else { if(c.kesesuaianPersen>=70) matchHigh++; }
        sumSevAll+=c.tingkatKeparahan; sumUrgAll+=c.urgensiPenanganan;
        if(c.kategori=="Keselamatan"){ sumSevKes+=c.tingkatKeparahan; sumUrgKes+=c.urgensiPenanganan; sumDampKes+=c.dampakMasyarakat; nKes++; }
        if(c.kategori=="Informasi"){ sumDampInfo+=c.dampakMasyarakat; nInfo++; }
    }
    std::cout<<"Relation (synthetic): mismatch="<<mismatch<<" mismatch_lowKes<=70="<<mismatchLow<<" match_highKes>=70="<<matchHigh<<"\n";
    std::cout<<" mean_sev_all="<<std::fixed<<std::setprecision(2)<<(sumSevAll/list.count())<<" mean_sev_keselamatan="<<(nKes?sumSevKes/nKes:0)<<"\n";
    std::cout<<" mean_urg_all="<<(sumUrgAll/list.count())<<" mean_urg_keselamatan="<<(nKes?sumUrgKes/nKes:0)<<"\n";
    std::cout<<" mean_dampak_keselamatan="<<(nKes?sumDampKes/nKes:0)<<" mean_dampak_informasi="<<(nInfo?sumDampInfo/nInfo:0)<<"\n";

    // score summary baseline
    calculateScoresForAll(list);
    std::vector<double> m1s,m2s,ss;
    for(const Node*cur=list.getHead();cur;cur=cur->next){ if(cur->data.statusData=="VALID"){ m1s.push_back(cur->data.skorM1); m2s.push_back(cur->data.skorM2); ss.push_back(cur->data.skorAkhir);} }
    printStats("M1", stats(m1s)); printStats("M2", stats(m2s)); printStats("S", stats(ss));

    // ranking baseline top/bottom
    RankingResult base = buildRanking(list);
    std::cout<<"Baseline top5:\n"; for(size_t i=0;i<base.valid.size() && i<5;i++){ auto &c=base.valid[i]; std::cout<<" "<<(i+1)<<") ID"<<c.id<<" M1="<<std::fixed<<std::setprecision(2)<<c.skorM1<<" M2="<<c.skorM2<<" S="<<c.skorAkhir<<" "<<c.kategori<<"\n"; }
    std::cout<<"Baseline bottom5:\n"; for(size_t i= base.valid.size()>5?base.valid.size()-5:0; i<base.valid.size(); i++){ auto &c=base.valid[i]; std::cout<<" "<<(i+1)<<") ID"<<c.id<<" M1="<<std::fixed<<std::setprecision(2)<<c.skorM1<<" M2="<<c.skorM2<<" S="<<c.skorAkhir<<" "<<c.kategori<<"\n"; }

    // sensitivity WHAT-IF (separate, does not change baseline weights)
    struct W{double w1,w2; const char*name;};
    std::vector<W> scen={{0.50,0.50,"baseline"},{0.60,0.40,"lebih_M1"},{0.40,0.60,"lebih_M2"},{0.70,0.30,"M1_dominan"},{0.30,0.70,"M2_dominan"}};
    // capture baseline scores per id
    std::map<int,double> baseS; std::map<int,std::string> catById; std::map<int,double> baseM1, baseM2;
    for(const Node*cur=list.getHead();cur;cur=cur->next){ baseS[cur->data.id]=cur->data.skorAkhir; catById[cur->data.id]=cur->data.kategori; baseM1[cur->data.id]=cur->data.skorM1; baseM2[cur->data.id]=cur->data.skorM2; }
    std::cout<<"Sensitivity (WHAT-IF, bobot baseline TIDAK diubah):\n";
    for(auto &w:scen){
        std::vector<Candidate> v;
        for(const Node*cur=list.getHead();cur;cur=cur->next){ if(cur->data.statusData!="VALID") continue; Candidate c=cur->data; c.skorAkhir = w.w1*c.skorM1 + w.w2*c.skorM2; v.push_back(c);} 
        // sort with same tie-break but using c.skorAkhir
        std::sort(v.begin(),v.end(),[](const Candidate&a,const Candidate&b){ if(a.skorAkhir!=b.skorAkhir) return a.skorAkhir>b.skorAkhir; if(a.skorM1!=b.skorM1) return a.skorM1>b.skorM1; return a.id<b.id; });
        int top1=v.empty()? -1:v[0].id;
        // rank changes vs baseline
        std::map<int,int> rankBase; for(size_t i=0;i<base.valid.size();i++) rankBase[base.valid[i].id]=(int)i+1;
        int changed=0; int maxMove=0; std::string maxMoveId;
        for(size_t i=0;i<v.size();i++){ int rb=rankBase[v[i].id]; int mv=std::abs((int)i+1-rb); if(mv>0) changed++; if(mv>maxMove){maxMove=mv; maxMoveId=std::to_string(v[i].id);} }
        std::cout<<" "<<w.name<<" ("<<std::fixed<<std::setprecision(2)<<w.w1<<","<<w.w2<<") top1=ID"<<top1<<" changedRanks="<<changed<<"/"<<v.size()<<" maxMove="<<maxMove<<" (ID"<<maxMoveId<<")\n";
        std::cout<<"  top3:"; for(size_t i=0;i<v.size()&&i<3;i++) std::cout<<" ID"<<v[i].id<<"(S="<<std::fixed<<std::setprecision(2)<<v[i].skorAkhir<<")"; std::cout<<"\n";
    }

    // normalization / max=min / division by zero checks
    std::cout<<"Checks:\n";
    std::cout<<" max==min kesesuaian? "<<(stats(kes).min==stats(kes).max?"YES":"NO")<<" ; max==min dampak? "<<(stats(dampak).min==stats(dampak).max?"YES":"NO")<<"\n";
    // simulate max==min
    SkorHasil same = konversiKesesuaianKlasifikasi(80,80,80,true);
    SkorHasilM2 sameD = konversiDampakMasyarakat(50,50,50,true);
    std::cout<<" simulate max==min => kesesuaianScore="<<same.nilai<<" dampakScore="<<sameD.nilai<<" (expected 50, no div0)\n";

    // outlier simple (IQR) for dampak
    std::vector<double> dv=dampak; std::sort(dv.begin(),dv.end());
    auto q = [&](double p){ double idx=p*(dv.size()-1); size_t lo=(size_t)idx; size_t hi=std::min(lo+1,dv.size()-1); double t=idx-lo; return dv[lo]*(1-t)+dv[hi]*t; };
    double q1=q(0.25), q3=q(0.75), iqr=q3-q1; double lo=q1-1.5*iqr, hi=q3+1.5*iqr;
    std::cout<<" dampak IQR: Q1="<<q1<<" Q3="<<q3<<" IQR="<<iqr<<" fences=["<<lo<<","<<hi<<"]\n";
    std::cout<<" dampak outliers:"; bool any=false; for(const Node*cur=list.getHead();cur;cur=cur->next){ if(cur->data.dampakMasyarakat<lo||cur->data.dampakMasyarakat>hi){ std::cout<<" ID"<<cur->data.id<<"="<<cur->data.dampakMasyarakat; any=true; } } if(!any) std::cout<<" (none)"; std::cout<<"\n";

    std::cout<<"VALIDATOR_DONE\n";
    return 0;
}
