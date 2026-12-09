# Laporan Proyek:Sistem Monitoring Pada Penyiraman Tanaman Otomatis

## 1. Analisis Masalah dan Bukti Empathize
petani yang merawat tanaman sering lupa kapan terakhir kali tiap tanaman disiram serta kesulitan menentukan tanaman mana yang paling kering dan perlu diprioritaskan untuk di siram lebih dulu. Selama ini, pencatatan jadwal siram hanya mengandalkan ingatan atau catatan tidak terstruktur, sehingga penyiraman sering terlambat atau dilakukan merata tanpa melihat kebutuhan kondisi masing-masing tanaman.

## 2. Solusi, Manfaat, dan Batasan
sistem ini membantu pengguna mencatat data tanaman, menghitung `prioritas` dan `status`, menampilkan tabel absensi jumlah per status serta rata-rata kelembaban, mengurutkan tanaman berdasarkan prioritas, dan mencari tanaman berdasarkan nama maupun `id`.

**Batasan:** Program berjalan di terminal tanpa sensor fisik, koneksi internet, antarmuka grafis (GUI), atau basis data eksternal; data disimpan di memori selama program berjalan tanpa penyimpanan file permanen maupun fitur edit/hapus data. Seluruh contoh data bersifat simulasi.

## 3. Rancangan Data, Pembagian Fungsi, dan Algoritma
### Rancangan Data (`struct Tanaman`)
Setiap entitas tanaman disimpan dalam `struct Tanaman` pada array `Tanaman data[MAX_DATA]` (`MAX_DATA = 25`):
- `id` (`int`): identitas unik positif tiap tanaman.
- `nama` (`char[35]`): nama atau jenis tanaman.
- `kelembaban` (`int`): tingkat kelembaban tanah saat ini (`0–100`%).
- `batas_min` (`int`): batas minimum kelembaban yang diharapkan (`0–100`%).
- `hari_siram` (`int`): jumlah hari sejak terakhir disiram (`>= 0`).
- `interval_hari` (`int`): interval penyiraman ideal dalam hari (`>= 1`).
- `skor_prioritas` (`int`) dan `status` (`char[15]`): hasil pengolahan prioritas penyiraman dan kondisi tanaman.

### Pembagian Fungsi Utama (`src/main.c`)
- **Input & teks:** `baca_angka()`, `baca_teks()`, dan `ke_huruf_kecil()` untuk membaca masukan secara aman, membersihkan karakter `\r\n` dan spasi awal, serta menyamakan huruf kecil saat pencarian nama.
- **Pengolahan:** `hitung_status_prioritas()` dan `muat_contoh()` untuk menghitung skor prioritas, menetapkan status kondisi, serta memuat 6 data contoh awal.
- **rekap:** `tambah_data()` dan `tampilkan_data()` untuk memvalidasi input baru, menampilkan tabel seluruh tanaman, serta menghitung jumlah per status dan rata-rata kelembaban.
- **Sorting & searching:** `urutkan_prioritas()`, `urutkan_id_naik()`, `cari_nama()`, dan `cari_id()` untuk mengurutkan dan mencari data dengan algoritma buatan sendiri.
- **Kendali menu:** `main()` menjalankan perulangan menu (`do ... while`) hingga pengguna memilih keluar (`0`).

### Alasan Pemilihan Algoritma Sorting dan Searching
- **Bubble Sort (`urutkan_prioritas`):** Mengurutkan data secara menurun berdasarkan `skor_prioritas` (dengan `kelembaban` lebih kecil sebagai pembeda saat skor sama). cukup untuk kapasitas `<= 25` data, dan memiliki flag pertukaran untuk berhenti lebih awal jika sudah terurut.
- **Linear Search (`cari_nama`):** Memeriksa elemen satu per satu menggunakan pencocokan huruf kecil (`strstr`) karena data nama tidak selalu terurut alfabetis dan pencarian kata kunci dapat menemukan lebih dari satu hasil.
- **Binary Search (`cari_id`):** Mempersempit rentang pencarian secara biner berdasarkan `id` numerik sekaligus menampilkan jumlah langkah pencarian, dengan memanggil `urutkan_id_naik()` terlebih dahulu agar array terurut naik sebelum pencarian dimulai.

## 4. Ringkasan Pengujian dan Kendala Pengembangan
Program dikompilasi dan diuji mencakup alur normal tambah/tampil/rekap, kondisi data kosong, pencarian nama/ID yang ditemukan dan tidak ditemukan, pengurutan prioritas dari data awal belum terurut, serta validasi input non-angka, nilai di luar rentang, dan kapasitas penuh.

Kendala utama saat pengembangan adalah potensi kesalahan pembacaan saat pengguna memasukkan huruf/karakter tak terduga atau menyisakan karakter baris baru (`\n`), yang diatasi dengan pembacaan baris per baris melalui `fgets()` dan `sscanf()`, pembersihan `\r\n` dan spasi depan, serta validasi rentang sebelum data disimpan.  