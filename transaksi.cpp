#include "transaksi.h"

Transaksi::Transaksi()
    : m_tanggal(QDate::currentDate())
    , m_tipe(TipeTransaksi::PENGELUARAN)
    , m_jumlah(0.0)
    , m_keterangan("")
{
}

Transaksi::Transaksi(const QDate &tanggal, TipeTransaksi tipe, double jumlah, const QString &keterangan)
    : m_tanggal(tanggal)
    , m_tipe(tipe)
    , m_jumlah(jumlah)
    , m_keterangan(keterangan)
{
}

QString Transaksi::toString() const
{
    QString tipeStr = (m_tipe == TipeTransaksi::PEMASUKAN) ? "MASUK" : "KELUAR";
    return QString("%1|%2|%3|%4")
        .arg(m_tanggal.toString("dd/MM/yyyy"))
        .arg(tipeStr)
        .arg(m_jumlah, 0, 'f', 2)
        .arg(m_keterangan);
}

Transaksi Transaksi::fromString(const QString &str)
{
    QStringList parts = str.split('|');
    if (parts.size() != 4) {
        return Transaksi();
    }
    
    QDate tanggal = QDate::fromString(parts[0], "dd/MM/yyyy");
    TipeTransaksi tipe = (parts[1] == "MASUK") ? TipeTransaksi::PEMASUKAN : TipeTransaksi::PENGELUARAN;
    double jumlah = parts[2].toDouble();
    QString keterangan = parts[3];
    
    return Transaksi(tanggal, tipe, jumlah, keterangan);
}
