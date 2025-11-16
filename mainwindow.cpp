#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QTableWidgetItem>
#include <QDate>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , db(new Database())
{
    ui->setupUi(this);
    
    // Set default date to today
    ui->dateEdit->setDate(QDate::currentDate());
    
    // Set default tipe transaksi
    ui->rbPengeluaran->setChecked(true);
    
    // Setup tabel
    ui->tabelHarian->setColumnCount(4);
    QStringList headers;
    headers << "Tanggal" << "Tipe" << "Jumlah" << "Keterangan";
    ui->tabelHarian->setHorizontalHeaderLabels(headers);
    ui->tabelHarian->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tabelHarian->setEditTriggers(QAbstractItemView::NoEditTriggers);
    
    // Initial update
    updateTabelHarian();
    updateRingkasanHarian();
    updateRingkasanMinggu();
    updateRingkasanBulan();
    updateStatistik();
}

MainWindow::~MainWindow()
{
    delete db;
    delete ui;
}

void MainWindow::on_btnTambah_clicked()
{
    QDate tanggal = ui->dateEdit->date();
    double jumlah = ui->spinJumlah->value();
    QString keterangan = ui->lineKeterangan->text().trimmed();
    
    if (jumlah <= 0) {
        QMessageBox::warning(this, "Peringatan", "Jumlah harus lebih dari 0!");
        return;
    }
    
    if (keterangan.isEmpty()) {
        QMessageBox::warning(this, "Peringatan", "Keterangan tidak boleh kosong!");
        return;
    }
    
    TipeTransaksi tipe = ui->rbPemasukan->isChecked() ? 
                         TipeTransaksi::PEMASUKAN : TipeTransaksi::PENGELUARAN;
    
    Transaksi transaksi(tanggal, tipe, jumlah, keterangan);
    
    if (db->tambahTransaksi(transaksi)) {
        QMessageBox::information(this, "Sukses", "Transaksi berhasil ditambahkan! ✅");
        
        // Reset form
        ui->spinJumlah->setValue(0);
        ui->lineKeterangan->clear();
        
        // Update tampilan
        updateTabelHarian();
        updateRingkasanHarian();
        updateRingkasanMinggu();
        updateRingkasanBulan();
        updateStatistik();
    } else {
        QMessageBox::critical(this, "Error", "Gagal menambahkan transaksi!");
    }
}

void MainWindow::on_btnHapus_clicked()
{
    int row = ui->tabelHarian->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Peringatan", "Pilih transaksi yang ingin dihapus!");
        return;
    }
    
    QMessageBox::information(this, "Info", 
        "Fitur hapus akan diimplementasikan di versi selanjutnya! 🚀");
}

void MainWindow::on_dateEdit_dateChanged(const QDate &date)
{
    Q_UNUSED(date);
    updateTabelHarian();
    updateRingkasanHarian();
}

void MainWindow::on_tabWidget_currentChanged(int index)
{
    // Update data saat tab berubah
    switch(index) {
        case 0: // Tab Harian
            updateTabelHarian();
            updateRingkasanHarian();
            break;
        case 1: // Tab Mingguan
            updateRingkasanMinggu();
            break;
        case 2: // Tab Bulanan
            updateRingkasanBulan();
            break;
        case 3: // Tab Statistik
            updateStatistik();
            break;
    }
}

void MainWindow::on_rbPemasukan_toggled(bool checked)
{
    Q_UNUSED(checked);
}

void MainWindow::on_rbPengeluaran_toggled(bool checked)
{
    Q_UNUSED(checked);
}

void MainWindow::updateTabelHarian()
{
    QDate tanggal = ui->dateEdit->date();
    QList<Transaksi> transaksiList = db->ambilTransaksiHarian(tanggal);
    
    ui->tabelHarian->setRowCount(0);
    
    for (const Transaksi &t : transaksiList) {
        int row = ui->tabelHarian->rowCount();
        ui->tabelHarian->insertRow(row);
        
        ui->tabelHarian->setItem(row, 0, 
            new QTableWidgetItem(t.getTanggal().toString("dd/MM/yyyy")));
        
        QString tipeStr = (t.getTipe() == TipeTransaksi::PEMASUKAN) ? "Pemasukan ➕" : "Pengeluaran ➖";
        ui->tabelHarian->setItem(row, 1, new QTableWidgetItem(tipeStr));
        
        ui->tabelHarian->setItem(row, 2, 
            new QTableWidgetItem(formatRupiah(t.getJumlah())));
        
        ui->tabelHarian->setItem(row, 3, 
            new QTableWidgetItem(t.getKeterangan()));
    }
    
    ui->tabelHarian->resizeColumnsToContents();
}

void MainWindow::updateRingkasanHarian()
{
    QDate tanggal = ui->dateEdit->date();
    QList<Transaksi> transaksiList = db->ambilTransaksiHarian(tanggal);
    
    double pemasukan = db->hitungTotalPemasukan(transaksiList);
    double pengeluaran = db->hitungTotalPengeluaran(transaksiList);
    double saldo = db->hitungSaldo(transaksiList);
    
    QString ringkasan = QString(
        "📅 Tanggal: %1\n"
        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n"
        "➕ Total Pemasukan: %2\n"
        "➖ Total Pengeluaran: %3\n"
        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n"
        "💰 Sisa Uang Hari Ini: %4\n"
    )
    .arg(tanggal.toString("dd MMMM yyyy"))
    .arg(formatRupiah(pemasukan))
    .arg(formatRupiah(pengeluaran))
    .arg(formatRupiah(saldo));
    
    ui->textRingkasanHarian->setPlainText(ringkasan);
    
    // Tampilkan pesan motivasi
    tampilkanPesanMotivasi(saldo);
}

void MainWindow::updateRingkasanMinggu()
{
    QList<Transaksi> transaksiList = db->ambilTransaksiMingguIni();
    
    double pemasukan = db->hitungTotalPemasukan(transaksiList);
    double pengeluaran = db->hitungTotalPengeluaran(transaksiList);
    double saldo = db->hitungSaldo(transaksiList);
    
    QString ringkasan = QString(
        "📊 RINGKASAN MINGGU INI\n"
        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n"
        "➕ Total Pemasukan: %1\n"
        "➖ Total Pengeluaran: %2\n"
        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n"
        "💰 Sisa: %3\n"
        "📈 Jumlah Transaksi: %4\n"
    )
    .arg(formatRupiah(pemasukan))
    .arg(formatRupiah(pengeluaran))
    .arg(formatRupiah(saldo))
    .arg(transaksiList.size());
    
    ui->textRingkasanMinggu->setPlainText(ringkasan);
}

void MainWindow::updateRingkasanBulan()
{
    QList<Transaksi> transaksiList = db->ambilTransaksiBulanIni();
    
    double pemasukan = db->hitungTotalPemasukan(transaksiList);
    double pengeluaran = db->hitungTotalPengeluaran(transaksiList);
    double saldo = db->hitungSaldo(transaksiList);
    
    QDate today = QDate::currentDate();
    
    QString ringkasan = QString(
        "📊 RINGKASAN BULAN %1\n"
        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n"
        "➕ Total Pemasukan: %2\n"
        "➖ Total Pengeluaran: %3\n"
        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n"
        "💰 Sisa: %4\n"
        "📈 Jumlah Transaksi: %5\n"
        "📅 Rata-rata per hari: %6\n"
    )
    .arg(today.toString("MMMM yyyy").toUpper())
    .arg(formatRupiah(pemasukan))
    .arg(formatRupiah(pengeluaran))
    .arg(formatRupiah(saldo))
    .arg(transaksiList.size())
    .arg(formatRupiah(db->hitungRataRataPengeluaranHarian()));
    
    ui->textRingkasanBulan->setPlainText(ringkasan);
}

void MainWindow::updateStatistik()
{
    Transaksi terbesar = db->cariPengeluaranTerbesar();
    double rataRata = db->hitungRataRataPengeluaranHarian();
    double persentase = db->hitungPersentasePengeluaran();
    
    QString pengeluaranTerbesar = "Belum ada data";
    if (terbesar.getJumlah() > 0) {
        pengeluaranTerbesar = QString("%1 - %2 (%3)")
            .arg(formatRupiah(terbesar.getJumlah()))
            .arg(terbesar.getKeterangan())
            .arg(terbesar.getTanggal().toString("dd/MM/yyyy"));
    }
    
    QString statistik = QString(
        "📊 STATISTIK KEUANGAN\n"
        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n\n"
        "🔥 Pengeluaran Terbesar:\n"
        "%1\n\n"
        "📉 Rata-rata Pengeluaran Harian:\n"
        "%2\n\n"
        "📊 Persentase Pengeluaran:\n"
        "%.2f%%\n\n"
        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n"
    )
    .arg(pengeluaranTerbesar)
    .arg(formatRupiah(rataRata))
    .arg(persentase);
    
    ui->textStatistik->setPlainText(statistik);
}

void MainWindow::tampilkanPesanMotivasi(double saldo)
{
    QString pesan;
    
    if (saldo < 0) {
        pesan = "⚠️ Hati-hati! Pengeluaranmu melebihi pemasukan!";
    } else if (saldo < 10000) {
        pesan = "💡 Uangmu tinggal sedikit, hemat ya!";
    } else if (saldo > 50000) {
        pesan = "🎉 Hebat! Kamu berhasil menghemat uang!";
    } else {
        pesan = "✨ Terus pertahankan kebiasaan baikmu!";
    }
    
    ui->labelMotivasi->setText(pesan);
}

QString MainWindow::formatRupiah(double jumlah)
{
    QString angka = QString::number(jumlah, 'f', 0);
    QString hasil = "Rp ";
    
    int count = 0;
    for (int i = angka.length() - 1; i >= 0; i--) {
        if (count == 3) {
            hasil = "." + hasil;
            count = 0;
        }
        hasil = angka[i] + hasil;
        count++;
    }
    
    return hasil;
}
