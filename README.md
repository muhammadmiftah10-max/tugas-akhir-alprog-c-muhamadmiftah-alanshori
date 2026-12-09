# Sistem Monitoring Pada Penyiraman Tanaman Otomatis
**Nama:** Muhammad Miftah Al Anshori  
**Kelas:** 1B  

## Ringkasan Masalah
petani yang merawat tanaman sering lupa kapan terakhir kali tiap tanaman disiram serta kesulitan menentukan tanaman mana yang paling kering dan perlu diprioritaskan untuk di siram lebih dulu. Selama ini, pencatatan jadwal siram hanya mengandalkan ingatan atau catatan tidak terstruktur, sehingga penyiraman sering terlambat atau dilakukan merata tanpa melihat kebutuhan kondisi masing-masing tanaman.


## Calon Pengguna
Petani yang menggunakan sistem penyiraman tanaman otomatis

## Solusi
sistem ini membantu pengguna mencatat data tanaman, menghitung `prioritas` dan `status`, menampilkan tabel absensi jumlah per status serta rata-rata kelembaban, mengurutkan tanaman berdasarkan prioritas, dan mencari tanaman berdasarkan nama maupun `id`.

## Batasan
Program berjalan di terminal tanpa sensor fisik, koneksi internet, antarmuka grafis (GUI), atau basis data eksternal; data disimpan di memori selama program berjalan tanpa penyimpanan file permanen maupun fitur edit/hapus data. Seluruh contoh data bersifat simulasi.

# Sistem Monitoring Pada Penyiraman Tanaman Otomatis

**Nama Lengkap:** Muhamad Miftah Al-Anshori  
**NIM:** 2611910    
**Kelas:** MKB 1B 

**Video Presentasi Via IG :** https://www.instagram.com/reel/DguuMF7TtpU/?avpt=eDRiZDI1M213aW5s

**Video Presentasi Via GDrive :** https://drive.google.com/file/d/1iWZvtR-W5zV0LtLQ99J_PhySLL7w22J7/view 

---

## 1. Ringkasan Masalah, Calon Pengguna, Solusi, dan Batasan
- **Masalah:** Pemilik tanaman yang merawat beberapa pot sekaligus sering lupa kapan terakhir menyiram dan kesulitan menentukan tanaman mana yang paling kering serta perlu diprioritaskan terlebih dahulu.
- **Calon Pengguna:** Pemilik tanaman rumahan atau pemula yang mengelola beberapa pot tanaman dengan tingkat kelembaban minimum dan jadwal penyiraman berbeda.
- **Solusi:** Program berbasis terminal dalam bahasa C yang menyimpan data tanaman dalam array `struct`, menghitung `skor_prioritas` dan `status` (`KRITIS`, `PERLU SIRAM`, `AMAN`), menyajikan tabel beserta rekapitulasi status dan rata-rata kelembaban, serta mengimplementasikan *sorting* dan *searching* buatan sendiri.
- **Batasan:** Berjalan di terminal tanpa sensor fisik, koneksi internet, antarmuka grafis (GUI), atau basis data eksternal; belum menggunakan penyimpanan file permanen maupun fitur edit/hapus data. Seluruh data contoh bersifat simulasi.

---

## 2. Daftar Fitur & Pemetaan Konsep (`src/main.c`)
| Fitur / Konsep | Lokasi Fungsi / Berkas | Keterangan |
| :--- | :--- | :--- |
| **Tambah Data & Validasi** | `tambah_data()`, `baca_angka()`, `baca_teks()` (`src/main.c`) | Kapasitas maksimal 25 data (`MAX_DATA`), validasi input non-angka, ID positif unik, dan rentang nilai. |
| **Tampilkan Data & Rekap** | `tampilkan_data()`, `hitung_status_prioritas()` (`src/main.c`) | Menampilkan tabel, jumlah per status (`MAU MATI`, `KUDU DI SIRAM`, `BIARIN AMAN`), dan rata-rata kelembaban. |
| **Array of `struct`** | `Tanaman data[MAX_DATA]` (`struct Tanaman`, `src/main.c`) | Menyimpan `id`, `nama`, `kelembaban`, `batas_min`, `hari_siram`, `interval_hari`, `skor_prioritas`, dan `status`. |
| **Sorting** | `urutkan_prioritas()` (`src/main.c`) | *Bubble Sort* menurun berdasarkan `skor_prioritas` (jika seri, `kelembaban` lebih kecil didahulukan). |
| **Searching** | `cari_nama()`, `cari_id()`, `urutkan_id_naik()` (`src/main.c`) | *Linear Search* berdasarkan nama/kata kunci (case-insensitive); *Binary Search* berdasarkan `id` setelah diurutkan menaik. |
| **loop & Menu** | `main()`, `muat_contoh()` (`src/main.c`) | Memuat 6 data contoh awal dan menjalankan menu berulang sampai memilih keluar (`0`). 

## Compiler / Lingkungan Pengujian
* **Sistem Operasi:** Windows 11 (64-bit)
* **Compiler:** GCC (MinGW-w64 / TDM-GCC)
* **Code Editor / IDE:** Visual Studio Code

## Perintah Kompilasi
Buka terminal pada folder utama proyek, lalu jalankan perintah berikut:
```bash
cd src
gcc main.c -o main.exe
```

## Cara Menjalankan
Setelah proses kompilasi berhasil, jalankan program melalui terminal dengan perintah:
```bash
./main.exe
```

## Contoh Penggunaan
```

/*MENAMBAH DATA TANAMAN*/

PILIH MENU: 1
ID TANAMAN: 7
NAMA TANAMAN: JAMBU
KELEMBAPAN TANAH: 60
MIN LEMBAB: 90
HARI TERAKHIR DI SIRAM: 3
INTERVAL PENYIRAMAN: 3
[BERHASIL] 'JAMBU' DITAMBAHKAN (PRIORITAS: 70% | STATUS: MAU MATI)

PILIH MENU: 1
ID TANAMAN: 1
ID UDAH DI GUNAKAN!!!
ID TANAMAN: 8
NAMA TANAMAN: JAMBU AIR
KELEMBAPAN TANAH: 40
MIN LEMBAB: 30
HARI TERAKHIR DI SIRAM: 2
INTERVAL PENYIRAMAN: 2
[BERHASIL] 'JAMBU AIR' DITAMBAHKAN (PRIORITAS: 16% | STATUS: KUDU DI SIRAM).

PILIH MENU: 1
ID TANAMAN: 9
ID UDAH DI GUNAKAN!!!
ID TANAMAN: 0
ID HARUS BERUPA ANGKA POSITIF!!!
ID TANAMAN: 10  
NAMA TANAMAN: JAMBU BATU
KELEMBAPAN TANAH: 80
MIN LEMBAB: 20
HARI TERAKHIR DI SIRAM: 2
INTERVAL PENYIRAMAN: 3
[BERHASIL] 'JAMBU BATU' DITAMBAHKAN (PRIORITAS: 2% | STATUS: BIARIN AMAN).

/*MENAMPILKAN DATA TANAMAN*/

ID   | NAMA             | KELEMBAPAN | MIN KELEMBAPAN | HARI/INTERVAL | PRIORITAS | STATUS     
--------------------------------------------------------------------------------
1    | DURIAN HITAM     |     60% |      40% |   2/4    |       4 | BIARIN AMAN
2    | DURIAN BOTAK     |     20% |      50% |   4/2    |      90 | MAU MATI   
3    | DURIAN PUTIH     |     50% |      40% |   1/5    |       5 | BIARIN AMAN
4    | DURIAN MERAH     |     30% |      40% |   6/7    |      20 | KUDU DI SIRAM
5    | DURIAN PINK      |     30% |      50% |   3/2    |      55 | MAU MATI   
6    | DURIAN UNGU      |     70% |      20% |   1/3    |       3 | BIARIN AMAN
--------------------------------------------------------------------------------
ABSEN: TOTAL 6 | MAU MATI: 2 | KUDU DI SIRAM: 1 | BIARIN AMAN: 3 | RATA KELEMBAPAN: 43.3%

/*MENAMPILKAN DATA DENGAN TINGKAT PRIORITAS*/

[MANTAPP] DATA BERHASIL DIURUTKAN DENGAN PRIORITAS NIH!!!

ID   | NAMA             | KELEMBAPAN | MIN KELEMBAPAN | HARI/INTERVAL | PRIORITAS | STATUS     
--------------------------------------------------------------------------------
2    | DURIAN BOTAK     |     20% |      50% |   4/2    |      90 | MAU MATI   
5    | DURIAN PINK      |     30% |      50% |   3/2    |      55 | MAU MATI   
4    | DURIAN MERAH     |     30% |      40% |   6/7    |      20 | KUDU DI SIRAM
3    | DURIAN PUTIH     |     50% |      40% |   1/5    |       5 | BIARIN AMAN
1    | DURIAN HITAM     |     60% |      40% |   2/4    |       4 | BIARIN AMAN
6    | DURIAN UNGU      |     70% |      20% |   1/3    |       3 | BIARIN AMAN
--------------------------------------------------------------------------------
ABSEN: TOTAL 6 | MAU MATI: 2 | KUDU DI SIRAM: 1 | BIARIN AMAN: 3 | RATA KELEMBAPAN: 43.3

/*PENCARIAN DENGAN NAMA*/

PILIH MENU: 4
MASUKAN NAMA TANAMAN: LECI
[HASIL] GA ADA TANAMAN NAMANNYA ITU!!! 'LECI'.
PILIH MENU: 4
MASUKAN NAMA TANAMAN: UNGU 
KETEMU -> ID: 6 | NAMA: DURIAN UNGU | KELEMBAPAN: 70% | PRIORITAS: 3 (BIARIN AMAN)

PILIH MENU: 5
MASUKAN ID TANAMAN YANG DICARI: 100
[HASIL] ID 100 TIDAK DI TEMUKAN (3 PENCARIAN DENGAN URUTAN NOMOR).
PILIH MENU: 4
MASUKAN NAMA TANAMAN: UNGU
KETEMU -> ID: 6 | NAMA: DURIAN UNGU | KELEMBAPAN: 70% | PRIORITAS: 3 (BIARIN AMAN)

/*PENCARIAN DENGAN NOMOR*/

PILIH MENU: 5
MASUKAN ID TANAMAN YANG DICARI: 100
[INI HASIL] ID 100 TIDAK DI TEMUKAN (3 PENCARIAN DENGAN URUTAN NOMOR)
ILIH MENU: 5
MASUKAN ID TANAMAN YANG DICARI: 2
[Ditemukan - 3 langkah] ID: 2 | Nama: DURIAN BOTAK | Lembab: 20% | Siram: 4/2 hr | MAU MATI (Skor 90)
```

## Dokumen Proyek
* [Usulan Masalah](docs/usulan-masalah.md)
* [Rancangan Program](docs/rancangan.md)
* [Laporan Tugas Akhir](docs/laporan.md)
* [Hasil Pengujian](docs/pengujian.md)
* [Catatan Proses](docs/catatan-proses.md)
* [Pernyataan Penggunaan AI](docs/penggunaan-ai.md)

## Keterbatasan Program
* Data berada di memori selama program berjalan, belum mendukung penyimpanan ke file atau fitur edit/hapus data, dan pemanggilan Binary Search mengurutkan array secara naik berdasarkan id.

## Sumber Pustaka / Kode yang Digunakan
* Pustaka standar bahasa C (stdio.h, stdlib.h, string.h, ctype.h), compiler gcc, materi perkuliahan Algoritma dan Pemrograman. 