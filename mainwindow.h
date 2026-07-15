#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLineEdit>
#include <QPushButton>
#include <QComboBox>
#include <QTableWidget>
#include <QLabel>
#include "vehiclemanager.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    VehicleManager manager; 

 
    QTableWidget* tableWidget;

    QLineEdit* idEdit;
    QLineEdit* brandEdit;
    QLineEdit* modelEdit;
    QLineEdit* priceEdit;
    QComboBox* typeCombo;
    QLineEdit* extraEdit;       
    QLabel* extraLabel;

    QLineEdit* searchEdit;
    QLineEdit* daysEdit;        
    QLabel* summaryTotal;
    QLabel* summaryAvailable;
    QLabel* summaryRented;
    QLabel* summaryRevenue;

    void setupUI();
    void refreshTable(const QList<Vehicle*>& list);
    void updateStatusBar();

private slots:
    void handleAddVehicle();
    void handleSearch();
    void handleRent();
    void handleReturn();
    void handleRemove();
    void handleTypeChanged(int index);
    void handleReset();
    void handleFilterAvailable();
};

#endif // MAINWINDOW_H

