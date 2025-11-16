# 💰 Daily Pocket Manager

Aplikasi pengatur uang saku harian yang dibuat dengan Qt Framework (C++).

## ✨ Fitur Utama

### 1. 📝 Input Data Harian

- Tambah transaksi pemasukan dan pengeluaran
- Tanggal otomatis (bisa diubah)
- Keterangan untuk setiap transaksi
- Data tersimpan otomatis ke file

### 2. 📊 Ringkasan Harian

- Menampilkan semua transaksi hari ini
- Total pemasukan dan pengeluaran
- Sisa saldo hari ini
- Tabel transaksi yang mudah dibaca

### 3. 📈 Ringkasan Mingguan

- Total pemasukan minggu ini
- Total pengeluaran minggu ini
- Sisa saldo mingguan
- Jumlah transaksi

### 4. 📅 Ringkasan Bulanan

- Total pemasukan bulan ini
- Total pengeluaran bulan ini
- Rata-rata pengeluaran per hari
- Jumlah transaksi bulan ini

### 5. 🔥 Statistik

- Pengeluaran terbesar (dengan tanggal dan keterangan)
- Rata-rata pengeluaran harian
- Persentase pengeluaran terhadap pemasukan

### 6. 💡 Pesan Motivasi

- Peringatan jika pengeluaran terlalu besar
- Pujian jika berhasil menghemat
- Tips finansial otomatis

### 7. 💾 Penyimpanan Otomatis

- Data tersimpan di file `uang_saku.txt`
- Format yang mudah dibaca
- Data tidak hilang saat aplikasi ditutup

## 🚀 Cara Menjalankan

### Prasyarat

- Qt 5.15 atau lebih baru
- Qt Creator (recommended) atau
- Compiler C++ (GCC, Clang, MSVC)

### Cara Build

#### Menggunakan Qt Creator:

1. Buka file `DailyPocketManager.pro` di Qt Creator
2. Klik tombol ▶️ Run (atau tekan Ctrl+R)
3. Aplikasi akan ter-compile dan berjalan otomatis

#### Menggunakan Command Line (macOS/Linux):

```bash
# Buat folder build
mkdir build
cd build

# Generate Makefile
qmake ../DailyPocketManager.pro

# Compile
make

# Jalankan
./DailyPocketManager
```

#### Menggunakan Command Line (Windows):

```cmd
# Buat folder build
mkdir build
cd build

# Generate Makefile
qmake ..\DailyPocketManager.pro

# Compile
nmake

# Jalankan
DailyPocketManager.exe
```

## 📁 Struktur Proyek

```
DailyPocketManager/
├── main.cpp                 # Entry point aplikasi
├── mainwindow.h/.cpp/.ui    # GUI utama
├── transaksi.h/.cpp         # Class model Transaksi
├── database.h/.cpp          # Class untuk manajemen data
├── DailyPocketManager.pro   # File project Qt
├── README.md                # Dokumentasi ini
└── uang_saku.txt           # File data (dibuat otomatis)
```

## 🎨 Screenshot

### Tab Harian

- Form input transaksi
- Tabel daftar transaksi
- Ringkasan saldo harian
- Pesan motivasi

### Tab Mingguan

- Ringkasan transaksi minggu ini
- Total pemasukan dan pengeluaran

### Tab Bulanan

- Ringkasan transaksi bulan ini
- Rata-rata pengeluaran per hari

### Tab Statistik

- Analisis pengeluaran terbesar
- Persentase pengeluaran
- Statistik keuangan

## 💡 Tips Penggunaan

1. **Catat Setiap Transaksi**: Jangan lupa mencatat setiap pemasukan dan pengeluaran, sekecil apapun
2. **Cek Statistik Rutin**: Lihat tab statistik untuk mengetahui pola pengeluaranmu
3. **Hemat Uang**: Perhatikan pesan motivasi dan sesuaikan kebiasaan keuanganmu
4. **Backup Data**: File `uang_saku.txt` bisa di-backup untuk keamanan

## 🔮 Fitur yang Akan Datang

- ✅ Hapus transaksi
- ✅ Edit transaksi
- ✅ Export ke Excel/PDF
- ✅ Grafik visualisasi
- ✅ Kategori pengeluaran
- ✅ Budget planner
- ✅ Reminder/notifikasi
- ✅ Multi-user dengan login

## 👨‍💻 Developer

Dibuat dengan ❤️ menggunakan Qt Framework

## 📄 Lisensi

Free to use untuk keperluan belajar dan personal.

---

**Selamat menggunakan Daily Pocket Manager! 💰✨**
