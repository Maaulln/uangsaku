#include "database.h"
#include <QFile>
#include <QTextStream>
#include <QDebug>

Database::Database(const QString &filename)
    : m_filename(filename)
{
    bacaDariFile();
}

bool Database::tambahTransaksi(const Transaksi &transaksi)
{
    m_transaksiList.append(transaksi);
    return simpanKeFile();
}

QList<Transaksi> Database::ambilSemuaTransaksi()
{
    return m_transaksiList;
}

QList<Transaksi> Database::ambilTransaksiHarian(const QDate &tanggal)
{
    QList<Transaksi> hasil;
    for (const Transaksi &t : m_transaksiList) {
        if (t.getTanggal() == tanggal) {
            hasil.append(t);
        }
    }
    return hasil;
}

QList<Transaksi> Database::ambilTransaksiMingguIni()
{
    QDate today = QDate::currentDate();
    QDate startOfWeek = today.addDays(-(today.dayOfWeek() - 1));
    
    QList<Transaksi> hasil;
    for (const Transaksi &t : m_transaksiList) {
        if (t.getTanggal() >= startOfWeek && t.getTanggal() <= today) {
            hasil.append(t);
        }
    }
    return hasil;
}

QList<Transaksi> Database::ambilTransaksiBulanIni()
{
    QDate today = QDate::currentDate();
    
    QList<Transaksi> hasil;
    for (const Transaksi &t : m_transaksiList) {
        if (t.getTanggal().month() == today.month() && 
            t.getTanggal().year() == today.year()) {
            hasil.append(t);
        }
    }
    return hasil;
}

double Database::hitungTotalPemasukan(const QList<Transaksi> &transaksiList)
{
    double total = 0.0;
    for (const Transaksi &t : transaksiList) {
        if (t.getTipe() == TipeTransaksi::PEMASUKAN) {
            total += t.getJumlah();
        }
    }
    return total;
}

double Database::hitungTotalPengeluaran(const QList<Transaksi> &transaksiList)
{
    double total = 0.0;
    for (const Transaksi &t : transaksiList) {
        if (t.getTipe() == TipeTransaksi::PENGELUARAN) {
            total += t.getJumlah();
        }
    }
    return total;
}

double Database::hitungSaldo(const QList<Transaksi> &transaksiList)
{
    return hitungTotalPemasukan(transaksiList) - hitungTotalPengeluaran(transaksiList);
}

double Database::hitungRataRataPengeluaranHarian()
{
    QList<Transaksi> bulanIni = ambilTransaksiBulanIni();
    if (bulanIni.isEmpty()) return 0.0;
    
    double totalPengeluaran = hitungTotalPengeluaran(bulanIni);
    int jumlahHari = QDate::currentDate().day();
    
    return totalPengeluaran / jumlahHari;
}

Transaksi Database::cariPengeluaranTerbesar()
{
    Transaksi terbesar;
    double maxJumlah = 0.0;
    
    for (const Transaksi &t : m_transaksiList) {
        if (t.getTipe() == TipeTransaksi::PENGELUARAN && t.getJumlah() > maxJumlah) {
            maxJumlah = t.getJumlah();
            terbesar = t;
        }
    }
    
    return terbesar;
}

double Database::hitungPersentasePengeluaran()
{
    double pemasukan = hitungTotalPemasukan(m_transaksiList);
    if (pemasukan == 0.0) return 0.0;
    
    double pengeluaran = hitungTotalPengeluaran(m_transaksiList);
    return (pengeluaran / pemasukan) * 100.0;
}

bool Database::simpanKeFile()
{
    QFile file(m_filename);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qDebug() << "Gagal membuka file untuk menulis:" << m_filename;
        return false;
    }
    
    QTextStream out(&file);
    for (const Transaksi &t : m_transaksiList) {
        out << t.toString() << "\n";
    }
    
    file.close();
    return true;
}

bool Database::bacaDariFile()
{
    QFile file(m_filename);
    if (!file.exists()) {
        qDebug() << "File tidak ditemukan, akan membuat file baru:" << m_filename;
        return true;
    }
    
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "Gagal membuka file untuk membaca:" << m_filename;
        return false;
    }
    
    m_transaksiList.clear();
    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (!line.isEmpty()) {
            Transaksi t = Transaksi::fromString(line);
            m_transaksiList.append(t);
        }
    }
    
    file.close();
    return true;
}
