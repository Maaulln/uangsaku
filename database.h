#ifndef DATABASE_H
#define DATABASE_H

#include <QList>
#include <QString>
#include <QDate>
#include "transaksi.h"

class Database
{
public:
    Database(const QString &filename = "uang_saku.txt");
    
    // CRUD Operations
    bool tambahTransaksi(const Transaksi &transaksi);
    QList<Transaksi> ambilSemuaTransaksi();
    QList<Transaksi> ambilTransaksiHarian(const QDate &tanggal);
    QList<Transaksi> ambilTransaksiMingguIni();
    QList<Transaksi> ambilTransaksiBulanIni();
    
    // Kalkulasi
    double hitungTotalPemasukan(const QList<Transaksi> &transaksiList);
    double hitungTotalPengeluaran(const QList<Transaksi> &transaksiList);
    double hitungSaldo(const QList<Transaksi> &transaksiList);
    
    // Statistik
    double hitungRataRataPengeluaranHarian();
    Transaksi cariPengeluaranTerbesar();
    double hitungPersentasePengeluaran();
    
private:
    QString m_filename;
    
    bool simpanKeFile();
    bool bacaDariFile();
    
    QList<Transaksi> m_transaksiList;
};

#endif // DATABASE_H
