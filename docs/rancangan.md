# Rancangan Sistem & Program Monitoring Pada Penyiraman Tanaman Otomatis

## 1. Alur Kerja
1. Inisialisasi array `data` bertipe `Tanaman` dengan kapasitas `MAX_DATA = 25`, `jumlah = 0`, dan `menu = -1`.
2. Panggil `muat_contoh(data, &jumlah)` untuk mengisi `6` data contoh tanaman dan menghitung `skor_prioritas` serta `status` masing-masing.
3. Jalankan perulangan `do ... while (menu != 0)`:
   - Tampilkan menu utama (`0` Keluar, `1` Tambah data, `2` Tampilkan data & rekap, `3` Urutkan prioritas dengan *Bubble Sort*, `4` Cari nama dengan *Linear Search*, `5` Cari ID dengan *Binary Search*).
   - Baca pilihan menu lewat `baca_angka()`. Jika input bukan angka valid atau di luar `0–5`, tampilkan pesan validasi dan ulangi loop.
   - Jika memilih `1`: jalankan `tambah_data(data, &jumlah)` untuk mengecek kapasitas `< MAX_DATA`, meminta input tervalidasi (`id` unik positif, `nama` tidak kosong, `kelembaban` dan `batas_min` `0–100`, `hari_siram >= 0`, `interval_hari >= 1`), menghitung prioritas/status, dan menambah `jumlah`.
   - Jika memilih `2`: jalankan `tampilkan_data(data, jumlah)` untuk menampilkan tabel data serta rekapitulasi jumlah per status (`KRITIS`, `PERLU SIRAM`, `AMAN`) dan rata-rata kelembaban.
   - Jika memilih `3`: jalankan `urutkan_prioritas(data, jumlah)` untuk mengurutkan array secara menurun berdasarkan `skor_prioritas` (seri -> `kelembaban` lebih kecil didahulukan), lalu tampilkan hasilnya.
   - Jika memilih `4`: jalankan `cari_nama(data, jumlah)` (*Linear Search* pada versi huruf kecil) untuk mencocokkan nama atau kata kunci tanaman.
   - Jika memilih `5`: jalankan `cari_id(data, jumlah)` yang mengurutkan data menaik berdasarkan `id` lewat `urutkan_id_naik()` lalu menjalankan *Binary Search* dan menampilkan jumlah langkahnya.
4. Akhiri program saat pengguna memilih `0`.

## 2. Rancangan `struct` dan Pembagian Fungsi (`src/main.c`)
- **`struct Tanaman`:** Menyimpan atribut `id`, `nama[35]`, `kelembaban`, `batas_min`, `hari_siram`, `interval_hari`, `skor_prioritas`, dan `status[15]`.
- **Fungsi utilitas input & string:**
  - `baca_angka()`: membaca baris input dengan `fgets()` dan memvalidasi format integer ketat lewat `sscanf(..., "%d %c", ...)`.
  - `baca_teks()`: menghapus karakter `\r\n`, membuang spasi di awal teks, dan menolak string kosong.
  - `ke_huruf_kecil()`: menyalin teks menjadi huruf kecil menggunakan `tolower()`.
- **Fungsi pengolahan & inisialisasi:**
  - `hitung_status_prioritas()`: menghitung `skor_prioritas` dari selisih kelembaban (`batas_min - kelembaban`) dan keterlambatan jadwal (`hari_siram - interval_hari`), lalu menetapkan status `MAU MATI`, `KUDU DI SIRAM`, atau `BIARIN AMAN`.
  - `muat_contoh()`: mengisi 6 data contoh awal dan menghitung prioritas/statusnya.
- **Fungsi manajemen & rekapitulasi:**
  - `tambah_data()`: memvalidasi kapasitas, keunikan/nilai `id`, teks nama, dan rentang nilai tiap kolom sebelum menyimpan data baru.
  - `tampilkan_data()`: mencetak tabel seluruh tanaman serta menghitung jumlah per status dan rata-rata kelembaban.
- **Fungsi sorting & searching:**
  - `urutkan_prioritas()`: *Bubble Sort* buatan sendiri untuk mengurutkan berdasarkan `skor_prioritas` menurun (dengan tie-breaker `kelembaban` lebih kecil).
  - `urutkan_id_naik()`: mengurutkan data menaik berdasarkan `id` sebelum pencarian biner.
  - `cari_nama()`: *Linear Search* buatan sendiri berdasarkan nama/kata kunci (case-insensitive).
  - `cari_id()`: *Binary Search* buatan sendiri berdasarkan `id` setelah data terurut menaik.

## 3. Kendala Awal dan Upaya Perbaikan
- **Kendala:** Saat pengguna memasukkan huruf/simbol pada input angka atau menekan Enter dengan spasi/karakter baris baru (`\n`), pembacaan input konvensional berisiko salah baca atau menyisakan karakter di *buffer*, serta *Binary Search* dapat gagal jika data tidak terurut menurut `id`.
- **Perbaikan:** Menerapkan `baca_angka()` berbasis `fgets()` + `sscanf()`, `baca_teks()` dengan pembersihan `\r\n` dan spasi depan, serta pemanggilan `urutkan_id_naik()` tepat sebelum proses pembelahan rentang pada `cari_id()`   