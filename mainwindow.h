#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QDate>
#include "database.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_btnTambah_clicked();
    void on_btnHapus_clicked();
    void on_dateEdit_dateChanged(const QDate &date);
    void on_tabWidget_currentChanged(int index);
    void on_rbPemasukan_toggled(bool checked);
    void on_rbPengeluaran_toggled(bool checked);

private:
    Ui::MainWindow *ui;
    Database *db;
    
    void updateTabelHarian();
    void updateRingkasanHarian();
    void updateRingkasanMinggu();
    void updateRingkasanBulan();
    void updateStatistik();
    void tampilkanPesanMotivasi(double saldo);
    
    QString formatRupiah(double jumlah);
};

#endif // MAINWINDOW_H
