const DATASET = [
  {
    "id": 1,
    "nama_pelapor": "Pelapor_1",
    "kategori": "Informasi",
    "kode_unit": "INF01",
    "kesesuaian_persen": 95.0,
    "tingkat_keparahan": 0,
    "dampak_masyarakat": 5,
    "urgensi_penanganan": 0,
    "status_data": "VALID",
    "data_origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": 2,
    "nama_pelapor": "Pelapor_2",
    "kategori": "Administrasi",
    "kode_unit": "ADM01",
    "kesesuaian_persen": 88.0,
    "tingkat_keparahan": 1,
    "dampak_masyarakat": 15,
    "urgensi_penanganan": 1,
    "status_data": "VALID",
    "data_origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": 3,
    "nama_pelapor": "Pelapor_3",
    "kategori": "Fasilitas",
    "kode_unit": "FAS01",
    "kesesuaian_persen": 82.0,
    "tingkat_keparahan": 2,
    "dampak_masyarakat": 60,
    "urgensi_penanganan": 2,
    "status_data": "VALID",
    "data_origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": 4,
    "nama_pelapor": "Pelapor_4",
    "kategori": "Lingkungan",
    "kode_unit": "LING01",
    "kesesuaian_persen": 78.0,
    "tingkat_keparahan": 3,
    "dampak_masyarakat": 120,
    "urgensi_penanganan": 3,
    "status_data": "VALID",
    "data_origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": 5,
    "nama_pelapor": "Pelapor_5",
    "kategori": "Keselamatan",
    "kode_unit": "KES01",
    "kesesuaian_persen": 90.0,
    "tingkat_keparahan": 4,
    "dampak_masyarakat": 220,
    "urgensi_penanganan": 4,
    "status_data": "VALID",
    "data_origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": 6,
    "nama_pelapor": "Pelapor_6",
    "kategori": "Keselamatan",
    "kode_unit": "KES01",
    "kesesuaian_persen": 85.0,
    "tingkat_keparahan": 3,
    "dampak_masyarakat": 180,
    "urgensi_penanganan": 4,
    "status_data": "VALID",
    "data_origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": 7,
    "nama_pelapor": "Pelapor_7",
    "kategori": "Fasilitas",
    "kode_unit": "LING01",
    "kesesuaian_persen": 60.0,
    "tingkat_keparahan": 2,
    "dampak_masyarakat": 55,
    "urgensi_penanganan": 2,
    "status_data": "VALID",
    "data_origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": 8,
    "nama_pelapor": "Pelapor_8",
    "kategori": "Lingkungan",
    "kode_unit": "LING01",
    "kesesuaian_persen": 75.0,
    "tingkat_keparahan": 2,
    "dampak_masyarakat": 80,
    "urgensi_penanganan": 2,
    "status_data": "VALID",
    "data_origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": 9,
    "nama_pelapor": "Pelapor_9",
    "kategori": "Administrasi",
    "kode_unit": "ADM01",
    "kesesuaian_persen": 70.0,
    "tingkat_keparahan": 2,
    "dampak_masyarakat": 30,
    "urgensi_penanganan": 1,
    "status_data": "VALID",
    "data_origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": 10,
    "nama_pelapor": "Pelapor_10",
    "kategori": "Informasi",
    "kode_unit": "INF01",
    "kesesuaian_persen": 92.0,
    "tingkat_keparahan": 1,
    "dampak_masyarakat": 12,
    "urgensi_penanganan": 1,
    "status_data": "VALID",
    "data_origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": 11,
    "nama_pelapor": "Pelapor_11",
    "kategori": "Fasilitas",
    "kode_unit": "FAS01",
    "kesesuaian_persen": 80.0,
    "tingkat_keparahan": 3,
    "dampak_masyarakat": 95,
    "urgensi_penanganan": 3,
    "status_data": "VALID",
    "data_origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": 12,
    "nama_pelapor": "Pelapor_12",
    "kategori": "Keselamatan",
    "kode_unit": "KES01",
    "kesesuaian_persen": 88.0,
    "tingkat_keparahan": 4,
    "dampak_masyarakat": 200,
    "urgensi_penanganan": 3,
    "status_data": "VALID",
    "data_origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": 13,
    "nama_pelapor": "Pelapor_13",
    "kategori": "Lingkungan",
    "kode_unit": "KES01",
    "kesesuaian_persen": 55.0,
    "tingkat_keparahan": 2,
    "dampak_masyarakat": 110,
    "urgensi_penanganan": 3,
    "status_data": "VALID",
    "data_origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": 14,
    "nama_pelapor": "Pelapor_14",
    "kategori": "Administrasi",
    "kode_unit": "ADM01",
    "kesesuaian_persen": 65.0,
    "tingkat_keparahan": 0,
    "dampak_masyarakat": 8,
    "urgensi_penanganan": 1,
    "status_data": "VALID",
    "data_origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": 15,
    "nama_pelapor": "Pelapor_15",
    "kategori": "Fasilitas",
    "kode_unit": "FAS01",
    "kesesuaian_persen": 77.0,
    "tingkat_keparahan": 1,
    "dampak_masyarakat": 45,
    "urgensi_penanganan": 2,
    "status_data": "VALID",
    "data_origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": 16,
    "nama_pelapor": "Pelapor_16",
    "kategori": "Informasi",
    "kode_unit": "LING01",
    "kesesuaian_persen": 50.0,
    "tingkat_keparahan": 0,
    "dampak_masyarakat": 3,
    "urgensi_penanganan": 0,
    "status_data": "VALID",
    "data_origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": 17,
    "nama_pelapor": "Pelapor_17",
    "kategori": "Keselamatan",
    "kode_unit": "KES01",
    "kesesuaian_persen": 83.0,
    "tingkat_keparahan": 2,
    "dampak_masyarakat": 140,
    "urgensi_penanganan": 3,
    "status_data": "VALID",
    "data_origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": 18,
    "nama_pelapor": "Pelapor_18",
    "kategori": "Lingkungan",
    "kode_unit": "LING01",
    "kesesuaian_persen": 72.0,
    "tingkat_keparahan": 1,
    "dampak_masyarakat": 70,
    "urgensi_penanganan": 2,
    "status_data": "VALID",
    "data_origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": 19,
    "nama_pelapor": "Pelapor_19",
    "kategori": "Administrasi",
    "kode_unit": "ADM01",
    "kesesuaian_persen": 68.0,
    "tingkat_keparahan": 3,
    "dampak_masyarakat": 40,
    "urgensi_penanganan": 3,
    "status_data": "VALID",
    "data_origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": 20,
    "nama_pelapor": "Pelapor_20",
    "kategori": "Fasilitas",
    "kode_unit": "FAS01",
    "kesesuaian_persen": 82.0,
    "tingkat_keparahan": 2,
    "dampak_masyarakat": 60,
    "urgensi_penanganan": 2,
    "status_data": "VALID",
    "data_origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": 21,
    "nama_pelapor": "Pelapor_21",
    "kategori": "Keselamatan",
    "kode_unit": "KES01",
    "kesesuaian_persen": 86.0,
    "tingkat_keparahan": 3,
    "dampak_masyarakat": 160,
    "urgensi_penanganan": 3,
    "status_data": "VALID",
    "data_origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": 22,
    "nama_pelapor": "Pelapor_22",
    "kategori": "Informasi",
    "kode_unit": "INF01",
    "kesesuaian_persen": 98.0,
    "tingkat_keparahan": 1,
    "dampak_masyarakat": 10,
    "urgensi_penanganan": 1,
    "status_data": "VALID",
    "data_origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": 23,
    "nama_pelapor": "Pelapor_23",
    "kategori": "Lingkungan",
    "kode_unit": "LING01",
    "kesesuaian_persen": 74.0,
    "tingkat_keparahan": 4,
    "dampak_masyarakat": 210,
    "urgensi_penanganan": 4,
    "status_data": "VALID",
    "data_origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": 24,
    "nama_pelapor": "Pelapor_24",
    "kategori": "Administrasi",
    "kode_unit": "FAS01",
    "kesesuaian_persen": 58.0,
    "tingkat_keparahan": 1,
    "dampak_masyarakat": 18,
    "urgensi_penanganan": 1,
    "status_data": "VALID",
    "data_origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": 25,
    "nama_pelapor": "Pelapor_25",
    "kategori": "Fasilitas",
    "kode_unit": "FAS01",
    "kesesuaian_persen": 90.0,
    "tingkat_keparahan": 0,
    "dampak_masyarakat": 25,
    "urgensi_penanganan": 1,
    "status_data": "VALID",
    "data_origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": 26,
    "nama_pelapor": "Pelapor_26",
    "kategori": "Keselamatan",
    "kode_unit": "KES01",
    "kesesuaian_persen": 91.0,
    "tingkat_keparahan": 4,
    "dampak_masyarakat": 220,
    "urgensi_penanganan": 4,
    "status_data": "VALID",
    "data_origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": 27,
    "nama_pelapor": "Pelapor_27",
    "kategori": "Lingkungan",
    "kode_unit": "LING01",
    "kesesuaian_persen": 79.0,
    "tingkat_keparahan": 2,
    "dampak_masyarakat": 85,
    "urgensi_penanganan": 2,
    "status_data": "VALID",
    "data_origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": 28,
    "nama_pelapor": "Pelapor_28",
    "kategori": "Informasi",
    "kode_unit": "INF01",
    "kesesuaian_persen": 100.0,
    "tingkat_keparahan": 0,
    "dampak_masyarakat": 0,
    "urgensi_penanganan": 1,
    "status_data": "VALID",
    "data_origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": 29,
    "nama_pelapor": "Pelapor_29",
    "kategori": "Administrasi",
    "kode_unit": "ADM01",
    "kesesuaian_persen": 73.0,
    "tingkat_keparahan": 2,
    "dampak_masyarakat": 35,
    "urgensi_penanganan": 2,
    "status_data": "VALID",
    "data_origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": 30,
    "nama_pelapor": "Pelapor_30",
    "kategori": "Fasilitas",
    "kode_unit": "FAS01",
    "kesesuaian_persen": 84.0,
    "tingkat_keparahan": 3,
    "dampak_masyarakat": 75,
    "urgensi_penanganan": 3,
    "status_data": "VALID",
    "data_origin": "SYNTHETIC",
    "seed": 42
  }
];

// K08 Demo Web - logika mencerminkan C++17 (simulasi UAS, data sintetis)
// Tidak ada backend; semua lokal di browser.

const CATEGORIES = ["Administrasi","Fasilitas","Lingkungan","Keselamatan","Informasi"];
const UNITS = ["ADM01","FAS01","LING01","KES01","INF01"];
const EXPECTED_UNIT = {Administrasi:"ADM01",Fasilitas:"FAS01",Lingkungan:"LING01",Keselamatan:"KES01",Informasi:"INF01"};
const CAT_SCORE = {Administrasi:50,Fasilitas:60,Lingkungan:70,Keselamatan:100,Informasi:25};

function isKnownCategory(k){ return Object.prototype.hasOwnProperty.call(CAT_SCORE,k); }
function isKnownUnit(u){ return UNITS.includes(u); }

function validateRecord(r){
  const reason = [];
  const missing = (r.id===null||r.id===undefined||r.id===""||isNaN(Number(r.id))||Number(r.id)<=0)
    || !r.nama_pelapor || !r.kategori || !r.kode_unit
    || r.kesesuaian_persen===""||r.kesesuaian_persen===null||isNaN(Number(r.kesesuaian_persen))
    || r.tingkat_keparahan===""||r.tingkat_keparahan===null||isNaN(Number(r.tingkat_keparahan))
    || r.dampak_masyarakat===""||r.dampak_masyarakat===null||isNaN(Number(r.dampak_masyarakat))
    || r.urgensi_penanganan===""||r.urgensi_penanganan===null||isNaN(Number(r.urgensi_penanganan));
  if(missing) return {status:"DATA_INCOMPLETE", reason:"field wajib kosong/tidak diketahui"};
  const id=Number(r.id); const kes=Number(r.kesesuaian_persen); const sev=Number(r.tingkat_keparahan); const damp=Number(r.dampak_masyarakat); const urg=Number(r.urgensi_penanganan);
  if(!Number.isInteger(id) || id<=0) return {status:"INVALID", reason:"id tidak valid"};
  if(!isKnownCategory(r.kategori)) return {status:"INVALID", reason:"kategori tidak dikenal"};
  if(!isKnownUnit(r.kode_unit)) return {status:"INVALID", reason:"kode_unit tidak dikenal"};
  if(!Number.isFinite(kes) || kes<0 || kes>100) return {status:"INVALID", reason:"kesesuaian_persen di luar rentang"};
  if(!Number.isInteger(sev) || sev<0 || sev>4) return {status:"INVALID", reason:"tingkat_keparahan di luar rentang"};
  if(!Number.isInteger(damp) || damp<0) return {status:"INVALID", reason:"dampak_masyarakat negatif"};
  if(!Number.isInteger(urg) || urg<0 || urg>4) return {status:"INVALID", reason:"urgensi_penanganan di luar rentang"};
  return {status:"VALID", reason:"ok"};
}

function konversiKategori(k){ if(!k) return {nilai:0,status:"DATA_INCOMPLETE"}; if(!isKnownCategory(k)) return {nilai:0,status:"INVALID"}; return {nilai:CAT_SCORE[k],status:"OK"}; }
function konversiJenisLayanan(kat,unit){
  if(!kat||!unit) return {nilai:0,status:"DATA_INCOMPLETE"};
  if(!isKnownCategory(kat)||!isKnownUnit(unit)) return {nilai:0,status:"INVALID"};
  return {nilai:(EXPECTED_UNIT[kat]===unit?100:50),status:"OK"};
}
function konversiKesesuaian(x,minV,maxV,known){
  if(!known) return {nilai:0,status:"DATA_INCOMPLETE"};
  if(x<0||x>100) return {nilai:0,status:"INVALID"};
  if(maxV===minV) return {nilai:50,status:"OK"};
  return {nilai:100*(x-minV)/(maxV-minV),status:"OK"};
}
function konversiKeparahan(level,known){ if(!known) return {nilai:0,status:"DATA_INCOMPLETE"}; if(level<0||level>4) return {nilai:0,status:"INVALID"}; return {nilai:level*25,status:"OK"}; }
function konversiDampak(x,minV,maxV,known){
  if(!known) return {nilai:0,status:"DATA_INCOMPLETE"};
  if(x<0) return {nilai:0,status:"INVALID"};
  if(maxV===minV) return {nilai:50,status:"OK"};
  return {nilai:100*(x-minV)/(maxV-minV),status:"OK"};
}
function konversiUrgensi(level,known){ if(!known) return {nilai:0,status:"DATA_INCOMPLETE"}; if(level<0||level>4) return {nilai:0,status:"INVALID"}; return {nilai:level*25,status:"OK"}; }

function calculateAll(records){
  // min/max from VALID only
  const valids = records.filter(r=>r.status_data==="VALID");
  let minKes=0,maxKes=0,minD=0,maxD=0;
  if(valids.length>0){
    minKes=maxKes=Number(valids[0].kesesuaian_persen);
    minD=maxD=Number(valids[0].dampak_masyarakat);
    for(const r of valids){
      const k=Number(r.kesesuaian_persen); const d=Number(r.dampak_masyarakat);
      if(k<minKes) minKes=k; if(k>maxKes) maxKes=k;
      if(d<minD) minD=d; if(d>maxD) maxD=d;
    }
  }
  return records.map(r=>{
    const out = {...r};
    if(r.status_data!=="VALID"){ out.skorM1=null; out.skorM2=null; out.skorAkhir=null; out.reason=statusReason(r); return out; }
    const sKat=konversiKategori(r.kategori).nilai;
    const sLay=konversiJenisLayanan(r.kategori,r.kode_unit).nilai;
    const sKes=konversiKesesuaian(Number(r.kesesuaian_persen),minKes,maxKes,true).nilai;
    const m1 = 0.50*sKat + 0.30*sLay + 0.20*sKes;
    const sPar=konversiKeparahan(Number(r.tingkat_keparahan),true).nilai;
    const sDam=konversiDampak(Number(r.dampak_masyarakat),minD,maxD,true).nilai;
    const sUrg=konversiUrgensi(Number(r.urgensi_penanganan),true).nilai;
    const m2 = 0.40*sPar + 0.35*sDam + 0.25*sUrg;
    out.skorM1=m1; out.skorM2=m2; out.skorAkhir=0.50*m1+0.50*m2; out.reason="ok";
    return out;
  });
}

function statusReason(r){
  const v = validateRecord(r); return v.reason;
}

function selectionSortRanking(arr){
  // manual selection sort (no Array.prototype.sort)
  const a = arr.slice();
  for(let i=0;i<a.length;i++){
    let best=i;
    for(let j=i+1;j<a.length;j++){
      if(better(a[j],a[best])) best=j;
    }
    if(best!==i){ const tmp=a[i]; a[i]=a[best]; a[best]=tmp; }
  }
  return a;
}
function better(a,b){
  if(a.skorAkhir!==b.skorAkhir) return a.skorAkhir>b.skorAkhir;
  if(a.skorM1!==b.skorM1) return a.skorM1>b.skorM1;
  return a.id<b.id;
}
function linearSearchById(records,id){
  for(const r of records){ if(Number(r.id)===Number(id)) return r; }
  return null;
}
function linearSearchByKategori(records,keyword){
  const k=String(keyword||"").toLowerCase();
  const out=[]; for(const r of records){ if(String(r.kategori).toLowerCase().indexOf(k)!==-1) out.push(r); } return out;
}
function fmt(x){
  if(x===null||x===undefined) return "-";
  // Round-half-even to match C++ std::fixed<<setprecision(2) behavior observed in this toolchain
  const eps = 1e-12;
  const sign = x < 0 ? -1 : 1;
  const ax = Math.abs(x);
  const scaled = ax * 100;
  const floor = Math.floor(scaled + eps);
  const frac = scaled - floor;
  let n;
  if (Math.abs(frac - 0.5) < 1e-9) {
    n = (floor % 2 === 0) ? floor : floor + 1; // banker's rounding
  } else {
    n = Math.round(scaled);
  }
  return (sign * n / 100).toFixed(2);
}
function escapeHtml(s){ return String(s).replace(/[&<>"]/g, c=>({"&":"&amp;","<":"&lt;",">":"&gt;","\"":"&quot;"}[c])); }

// State
let records = JSON.parse(JSON.stringify(DATASET));
let undoStack = []; // manual stack array used as LIFO (push/pop) for demo only; C++ uses manual linked-list stack

function pushUndo(action){ undoStack.push(action); renderStack(); }
function popUndo(){ if(undoStack.length===0) return null; const v=undoStack[undoStack.length-1]; undoStack=undoStack.slice(0,undoStack.length-1); renderStack(); return v; }

function renderTable(targetId, list, showScore){
  const el=document.getElementById(targetId);
  let html = '<table><thead><tr><th>ID</th><th>Nama</th><th>Kategori</th><th>Unit</th><th>Kesesuaian%</th><th>Parah</th><th>Dampak</th><th>Urgensi</th><th>Status</th>';
  if(showScore) html += '<th>M1</th><th>M2</th><th>S</th><th>Alasan</th>';
  html += '</tr></thead><tbody>';
  for(const r of list){
    const cls = r.status_data==="VALID"?"status-valid":(r.status_data==="DATA_INCOMPLETE"?"status-incomplete":"status-invalid");
    html += `<tr>
      <td>${r.id}</td><td>${escapeHtml(r.nama_pelapor)}</td><td>${escapeHtml(r.kategori)}</td><td>${escapeHtml(r.kode_unit)}</td>
      <td>${Number(r.kesesuaian_persen).toFixed(2)}</td><td>${r.tingkat_keparahan}</td><td>${r.dampak_masyarakat}</td><td>${r.urgensi_penanganan}</td>
      <td class="${cls}">${escapeHtml(r.status_data)}</td>`;
    if(showScore) html += `<td>${fmt(r.skorM1)}</td><td>${fmt(r.skorM2)}</td><td>${fmt(r.skorAkhir)}</td><td>${escapeHtml(r.reason||statusReason(r))}</td>`;
    html += '</tr>';
  }
  html += '</tbody></table>';
  el.innerHTML = html;
}

function refreshAll(){
  const scored = calculateAll(records);
  renderTable('tableData', scored, true);
  const ranking = selectionSortRanking(scored.filter(r=>r.status_data==="VALID"));
  renderRanking(ranking, scored);
  document.getElementById('countInfo').textContent = `Total: ${records.length} | VALID: ${scored.filter(r=>r.status_data==='VALID').length} | DATA_INCOMPLETE: ${scored.filter(r=>r.status_data==='DATA_INCOMPLETE').length} | INVALID: ${scored.filter(r=>r.status_data==='INVALID').length}`;
}
function renderRanking(ranking, scored){
  const el=document.getElementById('tableRanking');
  let html = '<table><thead><tr><th>Rank</th><th>ID</th><th>Kategori</th><th>M1</th><th>M2</th><th>S</th><th>Status</th></tr></thead><tbody>';
  for(let i=0;i<ranking.length;i++){ const r=ranking[i]; html += `<tr><td>${i+1}</td><td>${r.id}</td><td>${escapeHtml(r.kategori)}</td><td>${fmt(r.skorM1)}</td><td>${fmt(r.skorM2)}</td><td>${fmt(r.skorAkhir)}</td><td class="status-valid">VALID</td></tr>`; }
  html += '</tbody></table>';
  const nonValid = scored.filter(r=>r.status_data!=="VALID");
  if(nonValid.length>0){
    html += '<p><b>Non-VALID (tidak masuk ranking):</b></p><ul>' + nonValid.map(r=>`<li>ID ${r.id} [${escapeHtml(r.status_data)}] - ${escapeHtml(statusReason(r))}</li>`).join('') + '</ul>';
  } else {
    html += '<p>Semua record VALID (tidak ada yang dikecualikan).</p>';
  }
  el.innerHTML = html;
}

function renderStack(){
  const el=document.getElementById('stackView');
  if(undoStack.length===0){ el.innerHTML='<p>(riwayat kosong)</p>'; return; }
  const items = undoStack.slice().reverse().map((a,i)=>`<li>${i+1}. [${escapeHtml(a.type)}] ${escapeHtml(a.desc)}</li>`).join('');
  el.innerHTML = `<p>Size=${undoStack.length} (LIFO, terbaru di atas)</p><ol>${items}</ol>`;
}

function getForm(){
  return {
    id: document.getElementById('f_id').value.trim(),
    nama_pelapor: document.getElementById('f_nama').value.trim(),
    kategori: document.getElementById('f_kategori').value,
    kode_unit: document.getElementById('f_unit').value,
    kesesuaian_persen: document.getElementById('f_kesesuaian').value.trim(),
    tingkat_keparahan: document.getElementById('f_sev').value.trim(),
    dampak_masyarakat: document.getElementById('f_dampak').value.trim(),
    urgensi_penanganan: document.getElementById('f_urg').value.trim(),
    status_data: '', data_origin:'SYNTHETIC', seed:42
  };
}
function toRecord(f){
  const r = {
    id: Number(f.id), nama_pelapor:f.nama_pelapor, kategori:f.kategori, kode_unit:f.kode_unit,
    kesesuaian_persen: Number(f.kesesuaian_persen), tingkat_keparahan: Number(f.tingkat_keparahan),
    dampak_masyarakat: Number(f.dampak_masyarakat), urgensi_penanganan: Number(f.urgensi_penanganan),
    status_data:'VALID', data_origin:'SYNTHETIC', seed:42
  };
  const v = validateRecord({ ...f });
  r.status_data = v.status;
  // keep numeric NaN as 0? no, preserve but validation catches; use safe numbers
  if(f.kesesuaian_persen==="") r.kesesuaian_persen = NaN;
  if(f.tingkat_keparahan==="") r.tingkat_keparahan = NaN;
  if(f.dampak_masyarakat==="") r.dampak_masyarakat = NaN;
  if(f.urgensi_penanganan==="") r.urgensi_penanganan = NaN;
  return r;
}
function showMsg(msg, ok){ const el=document.getElementById('formMsg'); el.textContent=msg; el.className = ok?'msg ok':'msg err'; }

function addRecord(){
  const f=getForm(); const v=validateRecord(f);
  const r=toRecord(f); r.status_data=v.status;
  if(!Number.isInteger(r.id) || r.id<=0){ showMsg('ID harus integer > 0', false); return; }
  if(records.some(x=>Number(x.id)===r.id)){ showMsg('Gagal: ID duplikat', false); return; }
  // for incomplete keep numeric fields as null for display
  const rec = normalizeForStore(f,v.status);
  records.push(rec);
  pushUndo({type:'TAMBAH',desc:`Tambah ID ${rec.id}`, after:rec});
  showMsg(`Tambah ID ${rec.id} (status ${v.status}: ${v.reason})`, v.status==='VALID');
  refreshAll();
}
function normalizeForStore(f,status){
  return {
    id:Number(f.id), nama_pelapor:f.nama_pelapor, kategori:f.kategori, kode_unit:f.kode_unit,
    kesesuaian_persen: f.kesesuaian_persen===""? -1 : Number(f.kesesuaian_persen),
    tingkat_keparahan: f.tingkat_keparahan===""? -1 : Number(f.tingkat_keparahan),
    dampak_masyarakat: f.dampak_masyarakat===""? -1 : Number(f.dampak_masyarakat),
    urgensi_penanganan: f.urgensi_penanganan===""? -1 : Number(f.urgensi_penanganan),
    status_data: status, data_origin:'SYNTHETIC', seed:42
  };
}
function updateRecord(){
  const f=getForm(); const id=Number(f.id);
  const idx = records.findIndex(x=>Number(x.id)===id);
  if(idx<0){ showMsg('ID tidak ditemukan', false); return; }
  const before = {...records[idx]};
  const v=validateRecord(f);
  const rec=normalizeForStore(f,v.status);
  records[idx]=rec;
  pushUndo({type:'UBAH',desc:`Ubah ID ${id}`, before, after:rec});
  showMsg(`Update ID ${id} (status ${v.status}: ${v.reason})`, v.status==='VALID');
  refreshAll();
}
function deleteRecord(){
  const id=Number(document.getElementById('f_id').value.trim());
  const idx = records.findIndex(x=>Number(x.id)===id);
  if(idx<0){ showMsg('ID tidak ditemukan', false); return; }
  const before = {...records[idx]};
  records = records.filter(x=>Number(x.id)!==id);
  pushUndo({type:'HAPUS',desc:`Hapus ID ${id}`, before});
  showMsg(`Hapus ID ${id} berhasil`, true);
  refreshAll();
}
function doUndo(){
  const a = popUndo();
  if(!a){ showMsg('Undo gagal: stack kosong', false); return; }
  if(a.type==='TAMBAH'){
    records = records.filter(x=>Number(x.id)!==Number(a.after.id));
    showMsg(`Undo TAMBAH: ID ${a.after.id} dihapus kembali`, true);
  } else if(a.type==='HAPUS'){
    if(!records.some(x=>Number(x.id)===Number(a.before.id))) records.push(a.before);
    showMsg(`Undo HAPUS: ID ${a.before.id} dipulihkan`, true);
  } else if(a.type==='UBAH'){
    const idx = records.findIndex(x=>Number(x.id)===Number(a.before.id));
    if(idx>=0) records[idx]=a.before; else records.push(a.before);
    showMsg(`Undo UBAH: ID ${a.before.id} dikembalikan`, true);
  } else {
    showMsg('Undo tidak tersedia untuk aksi ini', false);
  }
  refreshAll();
}
function doSearch(){
  const mode=document.getElementById('s_mode').value;
  const key=document.getElementById('s_key').value.trim();
  const scored=calculateAll(records);
  let found=[];
  if(mode==='id') { const r = linearSearchById(scored, Number(key)); if(r) found=[r]; }
  else { found = linearSearchByKategori(scored, key); }
  renderTable('searchResult', found, true);
  document.getElementById('searchMsg').textContent = found.length?`Ditemukan ${found.length} record.`:'Tidak ditemukan.';
}
function resetData(){ records = JSON.parse(JSON.stringify(DATASET)); undoStack=[]; renderStack(); showMsg('Dataset sintetis (30 record, seed 42) dimuat ulang.', true); refreshAll(); }

document.addEventListener('DOMContentLoaded', ()=>{
  document.getElementById('btnAdd').addEventListener('click', addRecord);
  document.getElementById('btnUpdate').addEventListener('click', updateRecord);
  document.getElementById('btnDelete').addEventListener('click', deleteRecord);
  document.getElementById('btnUndo').addEventListener('click', doUndo);
  document.getElementById('btnSearch').addEventListener('click', doSearch);
  document.getElementById('btnReset').addEventListener('click', resetData);
  refreshAll(); renderStack();
});
