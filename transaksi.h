#ifndef TRANSAKSI_H
#define TRANSAKSI_H

#include <QString>
#include <QDate>

enum class TipeTransaksi {
    PEMASUKAN,
    PENGELUARAN
};

class Transaksi
{
public:
    Transaksi();
    Transaksi(const QDate &tanggal, TipeTransaksi tipe, double jumlah, const QString &keterangan);
    
    // Getters
    QDate getTanggal() const { return m_tanggal; }
    TipeTransaksi getTipe() const { return m_tipe; }
    double getJumlah() const { return m_jumlah; }
    QString getKeterangan() const { return m_keterangan; }
    
    // Setters
    void setTanggal(const QDate &tanggal) { m_tanggal = tanggal; }
    void setTipe(TipeTransaksi tipe) { m_tipe = tipe; }
    void setJumlah(double jumlah) { m_jumlah = jumlah; }
    void setKeterangan(const QString &keterangan) { m_keterangan = keterangan; }
    
    // Konversi ke string untuk penyimpanan
    QString toString() const;
    static Transaksi fromString(const QString &str);

private:
    QDate m_tanggal;
    TipeTransaksi m_tipe;
    double m_jumlah;
    QString m_keterangan;
};

#endif // TRANSAKSI_H
