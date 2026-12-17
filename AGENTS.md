# AGENTS.md — Aturan Kerja OpenCode (K08)

## Batas utama
- Gunakan **hanya OpenCode + Big Pickle** untuk bantuan AI. Jika Big Pickle limit/tidak tersedia/meminta biaya: **FULL STOP**.
- Jangan retry berulang, jangan auto-switch model/provider, jangan mengaktifkan billing/API berbayar.
- Kerja full online di GitHub Codespaces + repo GitHub, hanya kuota gratis. Jika kuota gratis habis/indikasi biaya: FULL STOP.
- Jangan menaruh token/password/API key/secret/kredensial di source, config, commit, atau chat.

## Standar teknis proyek
- Implementasi utama: **C++17** (g++), standard library. Python bukan implementasi/generator/validator utama.
- Data sintetis: **tepat 30 record**, fiktif, seed default `42`, reproducible.
- 6 materi wajib terintegrasi nyata: Sorting manual, Searching manual, Pointer, Linked List manual, Stack LIFO manual, Call Stack fungsi bertingkat.
- Dilarang mengganti materi wajib dengan `std::sort`, `std::find`, `std::list`, `std::stack`.
- Simpan presisi internal; tampilkan skor 2 desimal. Jangan bulatkan indikator sebelum agregasi.
- Status data: `VALID`, `DATA_INCOMPLETE`, `INVALID`. Hanya `VALID` masuk perhitungan/ranking.
- Formula/bobot/rubrik adalah simulasi UAS; bukan kebijakan resmi/sistem tanggap darurat/bukti empiris.

## Alur kerja per tahap
- Kerjakan 1 prompt/tahap sesuai urutan `01`–`12`; jangan loncat.
- Baca file proyek relevan sebelum mengubah. Jangan menimpa pekerjaan tanpa memeriksa.
- Ubah hanya file yang diperlukan tahap ini.
- Jangan klaim build/test berhasil tanpa bukti. Catat `PASS`/`FAIL`/`NOT RUN`.
- Setelah tahap selesai: laporkan file berubah, perintah dijalankan, hasil aktual, masalah tersisa; update `PROGRESS.md`.

## Git/publikasi
- Jangan commit/push/publish kecuali diminta eksplisit dan ada persetujuan publikasi.
- Sebelum push/publish: pastikan tidak ada secret/data pribadi; autentikasi valid; tidak ada indikasi biaya.
- Jika publikasi diblokir: catat `PUBLISH_BLOCKED`/`DEPLOY_BLOCKED`/`NOT VERIFIED` secara jujur.
