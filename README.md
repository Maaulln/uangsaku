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

## � Instalasi dan Setup

### 1️⃣ Instalasi Qt Framework

#### **macOS** 🍎

```bash
# Menggunakan Homebrew
brew install qt@5

# Atau install Qt 6
brew install qt

# Tambahkan Qt ke PATH (Qt 5)
echo 'export PATH="/usr/local/opt/qt@5/bin:$PATH"' >> ~/.zshrc
source ~/.zshrc

# Verifikasi instalasi
qmake --version
```

**Atau download installer resmi:**

- Kunjungi: https://www.qt.io/download-qt-installer
- Download Qt Online Installer untuk macOS
- Install minimal komponen: Qt 5.15.x atau Qt 6.x dengan Qt Creator

---

#### **Windows** 🪟

**Cara 1: Menggunakan Qt Online Installer (Recommended)**

1. Download installer dari: https://www.qt.io/download-qt-installer
2. Jalankan installer
3. Pilih komponen:
   - ✅ Qt 5.15.x atau Qt 6.x
   - ✅ MinGW atau MSVC compiler
   - ✅ Qt Creator IDE
4. Selesaikan instalasi

**Cara 2: Menggunakan Chocolatey**

```powershell
# Install Qt
choco install qt-sdk

# Verifikasi
qmake --version
```

---

#### **Linux** 🐧

```bash
# Ubuntu/Debian
sudo apt update
sudo apt install qt5-default qtcreator build-essential

# Fedora
sudo dnf install qt5-devel qt-creator

# Arch Linux
sudo pacman -S qt5-base qt-creator

# Verifikasi instalasi
qmake --version
```

---

### 2️⃣ Clone atau Download Project

```bash
# Clone dari GitHub
git clone https://github.com/Maaulln/uangsaku.git
cd uangsaku

# Atau download ZIP dan extract
```

---

### 3️⃣ Build dan Run Project

#### **Opsi A: Menggunakan Qt Creator** (Paling Mudah! 🎯)

1. **Buka Qt Creator**
2. **File → Open File or Project**
3. **Pilih file** `DailyPocketManager.pro`
4. **Klik Configure Project** (pilih kit yang sesuai)
5. **Tekan tombol ▶️ Run** atau `Ctrl+R` (Windows/Linux) / `Cmd+R` (macOS)
6. **Aplikasi akan otomatis ter-compile dan berjalan!** 🚀

---

#### **Opsi B: Menggunakan Command Line**

**macOS/Linux:**

```bash
# Masuk ke folder project
cd /path/to/uangsaku

# Buat folder build
mkdir build
cd build

# Generate Makefile dengan qmake
qmake ../DailyPocketManager.pro

# Compile project
make

# Jalankan aplikasi
./DailyPocketManager
```

**Windows (MinGW):**

```cmd
# Masuk ke folder project
cd C:\path\to\uangsaku

# Buat folder build
mkdir build
cd build

# Generate Makefile
qmake ..\DailyPocketManager.pro

# Compile
mingw32-make

# Jalankan
DailyPocketManager.exe
```

**Windows (MSVC):**

```cmd
# Buka Developer Command Prompt for Visual Studio
cd C:\path\to\uangsaku
mkdir build
cd build

# Generate Makefile
qmake ..\DailyPocketManager.pro

# Compile
nmake

# Jalankan
DailyPocketManager.exe
```

---

#### **Opsi C: Menggunakan VS Code**

1. **Install Extension:**

   - C/C++ (Microsoft)
   - Qt tools (optional)

2. **Buka folder project di VS Code**

3. **Build via terminal:**

   ```bash
   mkdir build && cd build
   qmake ../DailyPocketManager.pro
   make
   ```

4. **Run:**
   ```bash
   ./DailyPocketManager
   ```

---

## 🔧 Troubleshooting

### ❌ "qmake: command not found"

**Solusi:**

```bash
# macOS
export PATH="/usr/local/opt/qt@5/bin:$PATH"

# Linux - tambahkan ke ~/.bashrc atau ~/.zshrc
export PATH="/usr/lib/qt5/bin:$PATH"

# Windows - tambahkan ke System Environment Variables
C:\Qt\5.15.2\mingw81_64\bin
```

### ❌ "Project ERROR: Unknown module(s) in QT: widgets"

**Solusi:** Install Qt widgets module

```bash
# Ubuntu/Debian
sudo apt install qtbase5-dev

# macOS
brew reinstall qt@5
```

### ❌ Build error pada Windows

**Solusi:** Pastikan menggunakan compiler yang sesuai (MinGW atau MSVC) dengan versi Qt yang terinstall

---

## ✅ Verifikasi Instalasi

Setelah build berhasil, Anda akan melihat:

```
✓ File executable: DailyPocketManager (atau .exe di Windows)
✓ Aplikasi berjalan dengan GUI window
✓ Bisa menambah transaksi dan melihat ringkasan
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
