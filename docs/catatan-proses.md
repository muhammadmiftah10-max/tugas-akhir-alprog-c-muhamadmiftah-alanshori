# Catatan Proses 

## Entri 1 — Tahap 1: Penetapan Masalah, Pengguna, dan Rencana Data 
- **Pekerjaan yang dilakukan:** Mengamati kebiasaan merawat beberapa tanaman dan merancang ruang lingkup sistem monitoring tanaman 
- **Kendala :** Memutuskan membatasi program pada aplikasi terminal tanpa sensor fisik, basis data, atau penyimpanan file permanen agar fokus pada logika pemrograman C, pengolahan prioritas penyiraman, *sorting*, dan *searching*.
- **Perubahan yang dibuat:** Menetapkan `struct Tanaman` (`id`, `nama`, `kelembaban`, `batas_min`, `hari_siram`, `interval_hari`, `skor_prioritas`, `status`)

## Entri 2 — Tahap 2: Rancangan Fungsi, Algoritma, dan Penanganan Input 
- **Pekerjaan yang dilakukan:** Menulis kode `src/main.c` dengan fungsi pengolahan status/urgensi (`hitung_status_urgensi`), tambah/tampil data (`tambah_data`, `tampilkan_data`), *Bubble Sort* (`urutkan_urgensi`), *Linear Search* (`cari_nama`), dan *Binary Search* (`cari_id_binary`).
- **Kendala / Keputusan:** Input huruf atau karakter tak terduga saat membaca angka maupun teks dapat memicu kesalahan pembacaan atau menyisakan karakter baris baru (`\n`), serta *Binary Search* berisiko gagal jika data belum terurut berdasarkan `id`.
- **Perubahan yang dibuat:**
  - *Sebelum:* Membaca input nomor secara langsung tanpa pembersihan baris/sisa karakter.
  - *Sesudah:* Menambahkan `baca_angka()` berbasis `fgets()` + `sscanf()`, `baca_teks()` untuk merapikan spasi dan `\r\n`, serta memanggil `urutkan_id_menaik()` sebelum *Binary Search*.

## Entri 3 — Tahap 3: Pengujian, Repositori GitHub, dan Video Presentasi 
- **Pekerjaan yang dilakukan:** Menguji skenario alur normal, data kosong, pencarian ditemukan/tidak ditemukan, *Bubble Sort* dari data awal acak, serta validasi input/rentang; menghubungkan VS Code ke repositori GitHub.  