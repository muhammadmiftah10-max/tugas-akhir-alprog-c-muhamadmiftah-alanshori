# Usulan Masalah: Sistem Monitoring Pada Penyiraman Tanaman Otomatis

## 1. Masalah dan Calon Pengguna
petani yang merawat tanaman sering lupa kapan terakhir kali tiap tanaman disiram serta kesulitan menentukan tanaman mana yang paling kering dan perlu diprioritaskan untuk di siram lebih dulu. Selama ini, pencatatan jadwal siram hanya mengandalkan ingatan atau catatan tidak terstruktur, sehingga penyiraman sering terlambat atau dilakukan merata tanpa melihat kebutuhan kondisi masing-masing tanaman.

## 2. Bukti Empathize
Berdasarkan pengamatan dan obrolan singkat dengan abang saya sebagai petani perawat tanaman, kesulitan muncul ketika jumlah tanaman mulai bertambah dan tiap jenis tanaman memiliki tingkat kelembaban tanah serta interval penyiraman yang berbeda. Tanpa ringkasan kondisi yang jelas, tanaman yang lebih kering atau sudah melewati jadwal siram baru disadari setelah kondisinya menurun.

## 3. Solusi, Manfaat, dan Batasan
sistem ini membantu pengguna mencatat data tanaman, menghitung `prioritas` dan `status`, menampilkan tabel absensi jumlah per status serta rata-rata kelembaban, mengurutkan tanaman berdasarkan prioritas, dan mencari tanaman berdasarkan nama maupun `id`.

**Batasan:** Program berjalan di terminal tanpa sensor fisik, koneksi internet, antarmuka grafis (GUI), atau basis data eksternal; data disimpan di memori selama program berjalan tanpa penyimpanan file permanen maupun fitur edit/hapus data. Seluruh contoh data bersifat simulasi.  