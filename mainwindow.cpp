#include "mainwindow.h"
#include "car.h"
#include "motorcycle.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QInputDialog>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Vehicle Rental Manager");
    resize(900, 600);

    manager.loadFromFile(); 

    setupUI();
    refreshTable(manager.getAllVehicles());
}

MainWindow::~MainWindow()
{
    manager.saveToFile(); 
}

// Instead of using designer file created ui components
void MainWindow::setupUI()
{
    QWidget* central = new QWidget(this);
    setCentralWidget(central);

    QVBoxLayout* mainLayout = new QVBoxLayout(central);

    // Input form's grid layout
    QGridLayout* formLayout = new QGridLayout();
    formLayout->setSpacing(6);

    QLabel* idLabel = new QLabel("ID:");
    idEdit = new QLineEdit();
    idEdit->setPlaceholderText("e.g. V001");

    QLabel* brandLabel = new QLabel("Brand:");
    brandEdit = new QLineEdit();

    QLabel* modelLabel = new QLabel("Model:");
    modelEdit = new QLineEdit();

    QLabel* priceLabel = new QLabel("Price/Day:");
    priceEdit = new QLineEdit();
    priceEdit->setPlaceholderText("0.00");

    QLabel* typeLabel = new QLabel("Type:");
    typeCombo = new QComboBox();
    typeCombo->addItem("Car");
    typeCombo->addItem("Motorcycle");

    extraLabel = new QLabel("Doors:");
    extraEdit = new QLineEdit();

    // Arranging in rows
    formLayout->addWidget(idLabel, 0, 0);
    formLayout->addWidget(idEdit, 0, 1);
    formLayout->addWidget(brandLabel, 0, 2);
    formLayout->addWidget(brandEdit, 0, 3);

    formLayout->addWidget(modelLabel, 1, 0);
    formLayout->addWidget(modelEdit, 1, 1);
    formLayout->addWidget(priceLabel, 1, 2);
    formLayout->addWidget(priceEdit, 1, 3);

    formLayout->addWidget(typeLabel, 2, 0);
    formLayout->addWidget(typeCombo, 2, 1);
    formLayout->addWidget(extraLabel, 2, 2);
    formLayout->addWidget(extraEdit, 2, 3);

    mainLayout->addLayout(formLayout);

    // Action buttons put all in one row
    QHBoxLayout* actionRow = new QHBoxLayout();
    QPushButton* btnAdd = new QPushButton("Add Vehicle");
    QPushButton* btnSearch = new QPushButton("Search");
    QPushButton* btnRent = new QPushButton("Rent");
    QPushButton* btnReturn = new QPushButton("Return");
    QPushButton* btnRemove = new QPushButton("Remove");
    QPushButton* btnReset = new QPushButton("Show All");
    QPushButton* btnAvail = new QPushButton("Available Only");

    actionRow->addWidget(btnAdd);
    actionRow->addWidget(btnSearch);
    actionRow->addWidget(btnRent);
    actionRow->addWidget(btnReturn);
    actionRow->addWidget(btnRemove);
    actionRow->addWidget(btnReset);
    actionRow->addWidget(btnAvail);

    mainLayout->addLayout(actionRow);

    // Search bar though id
    QHBoxLayout* searchRow = new QHBoxLayout();
    searchEdit = new QLineEdit();
    searchEdit->setPlaceholderText("Enter vehicle ID to search");
    searchRow->addWidget(new QLabel("Search ID:"));
    searchRow->addWidget(searchEdit);
    mainLayout->addLayout(searchRow);

    // Table for showing vehicles
    tableWidget = new QTableWidget(0, 6);
    tableWidget->setHorizontalHeaderLabels({"Type", "ID", "Brand", "Model", "Price/Day", "Status"});
    tableWidget->horizontalHeader()->setStretchLastSection(true);
    tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    mainLayout->addWidget(tableWidget);

    // Summary labels at the bottom
    QHBoxLayout* summaryRow = new QHBoxLayout();
    summaryTotal = new QLabel("Total: 0");
    summaryAvailable = new QLabel("Available: 0");
    summaryRented = new QLabel("Rented: 0");
    summaryRevenue = new QLabel("Active Revenue: R0.00");
    summaryRow->addWidget(summaryTotal);
    summaryRow->addWidget(summaryAvailable);
    summaryRow->addWidget(summaryRented);
    summaryRow->addWidget(summaryRevenue);
    mainLayout->addLayout(summaryRow);

    // Line hidden edit for days 
    daysEdit = new QLineEdit();
    daysEdit->setPlaceholderText("Number of days");

    // Connecting slots and signals
    connect(btnAdd, &QPushButton::clicked, this, &MainWindow::handleAddVehicle);
    connect(btnSearch, &QPushButton::clicked, this, &MainWindow::handleSearch);
    connect(btnRent, &QPushButton::clicked, this, &MainWindow::handleRent);
    connect(btnReturn, &QPushButton::clicked, this, &MainWindow::handleReturn);
    connect(btnRemove, &QPushButton::clicked, this, &MainWindow::handleRemove);
    connect(btnReset, &QPushButton::clicked, this, &MainWindow::handleReset);
    connect(btnAvail, &QPushButton::clicked, this, &MainWindow::handleFilterAvailable);
    connect(typeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::handleTypeChanged);
}

// Slot implementations

void MainWindow::handleAddVehicle()
{
    QString id = idEdit->text().trimmed();
    QString brand = brandEdit->text().trimmed();
    QString model = modelEdit->text().trimmed();
    double price = priceEdit->text().toDouble();
    QString type = typeCombo->currentText();

    if (id.isEmpty() || brand.isEmpty() || model.isEmpty() || price <= 0.0) {
        QMessageBox::warning(this, "Input Error", "ERROR!!! Please fill all fields with valid values.");
        return;
    }

    int extra = extraEdit->text().toInt();
    Vehicle* v = nullptr;
    if (type == "Car") {
        v = new Car(id, brand, model, price, extra);
    } else if (type == "Motorcycle") {
        v = new Motorcycle(id, brand, model, price, extra);
    }

    if (!manager.addVehicle(v)) {
        delete v;   // To avoid a memory leak
        QMessageBox::information(this, "Duplicate ID", "Sorry!!! A vehicle with this ID already exists.");
        return;
    }

    refreshTable(manager.getAllVehicles());
    // After adding clear inputs
    idEdit->clear();
    brandEdit->clear();
    modelEdit->clear();
    priceEdit->clear();
    extraEdit->clear();
}

void MainWindow::handleSearch()
{
    QString id = searchEdit->text().trimmed();
    if (id.isEmpty()) {
        refreshTable(manager.getAllVehicles());
        return;
    }

    Vehicle* v = manager.findVehicle(id);
    if (v) {
        QList<Vehicle*> single;
        single.append(v);
        refreshTable(single);
    } else {
        QMessageBox::information(this, "Not Found", "No vehicle with that ID.");
        refreshTable(QList<Vehicle*>());
    }
}

void MainWindow::handleRent()
{
    QString id = searchEdit->text().trimmed();
    if (id.isEmpty()) {
        QMessageBox::warning(this, "Chose vehicle", "Input an ID to rent.");
        return;
    }

    bool ok;
    int days = QInputDialog::getInt(this, "Rental Days", "Input number of days:", 1, 1, 365, 1, &ok);
    if (!ok) return;

    double cost = 0.0;
    if (manager.rentVehicle(id, days, cost)) {
        QMessageBox::information(this, "Rented",
            QString("Vehicle %1 rented for %2 days. Total cost: R%3")
            .arg(id).arg(days).arg(cost, 0, 'f', 2));
        refreshTable(manager.getAllVehicles());
    } else {
        QMessageBox::warning(this, "Rent unsuccessful",
            "ERROR!!! It may already be rented or ID is invalid.");
    }
}

void MainWindow::handleReturn()
{
    QString id = searchEdit->text().trimmed();
    if (id.isEmpty()) {
        QMessageBox::warning(this, "Chose vehicle", "Input an ID to return.");
        return;
    }

    if (manager.returnVehicle(id)) {
        QMessageBox::information(this, "Returned", "Vehicle has been returned.");
        refreshTable(manager.getAllVehicles());
    } else {
        QMessageBox::warning(this, "Return Failed",
            "ERROR!!! Vehicle not found or not currently rented.");
    }
}

void MainWindow::handleRemove()
{
    QString id = searchEdit->text().trimmed();
    if (id.isEmpty()) {
        QMessageBox::warning(this, "Chose vehicle", "Input an ID to remove.");
        return;
    }

    if (manager.removeVehicle(id)) {
        QMessageBox::information(this, "Removed", "Vehicle removed from the system.");
        refreshTable(manager.getAllVehicles());
    } else {
        QMessageBox::warning(this, "Remove Failed",
            "ERROR!!! ID not found or vehicle is currently rented.");
    }
}

void MainWindow::handleReset()
{
    searchEdit->clear();
    refreshTable(manager.getAllVehicles());
}

// Show only available vehicles using filter
void MainWindow::handleFilterAvailable()
{
    QList<Vehicle*> all = manager.getAllVehicles();
    QList<Vehicle*> available;
    // For consistency with manager I'm using a java-style iterator
    QListIterator<Vehicle*> it(all);
    while (it.hasNext()) {
        Vehicle* v = it.next();
        if (!v->getIsRented()) {
            available.append(v);
        }
    }
    refreshTable(available);
}

// When the vehicle type changes switch extra label
void MainWindow::handleTypeChanged(int index)
{
    if (index == 0) {
        extraLabel->setText("Doors:");
        extraEdit->setPlaceholderText("e.g. 4");
    } else {
        extraLabel->setText("Engine cc:");
        extraEdit->setPlaceholderText("e.g. 600");
    }
}

// The table widget recieves update with a given list
void MainWindow::refreshTable(const QList<Vehicle*>& list)
{
    tableWidget->setRowCount(0);
    for (auto v : list) {
        int row = tableWidget->rowCount();
        tableWidget->insertRow(row);

        tableWidget->setItem(row, 0, new QTableWidgetItem(v->getVehicleType()));
        tableWidget->setItem(row, 1, new QTableWidgetItem(v->getId()));
        tableWidget->setItem(row, 2, new QTableWidgetItem(v->getBrand()));
        tableWidget->setItem(row, 3, new QTableWidgetItem(v->getModel()));
        tableWidget->setItem(row, 4, new QTableWidgetItem(QString("R%1").arg(v->getPricePerDay(), 0, 'f', 2)));
        tableWidget->setItem(row, 5, new QTableWidgetItem(v->getIsRented() ? "Rented" : "Available"));
    }

    updateStatusBar();
}

// The summary counts and revenue get updated
void MainWindow::updateStatusBar()
{
    QList<Vehicle*> all = manager.getAllVehicles();
    int total = all.size();
    int available = manager.countAvailableVehicles();
    int rented = total - available;
    double rev = manager.totalActiveRevenue();

    summaryTotal->setText(QString("Total: %1").arg(total));
    summaryAvailable->setText(QString("Available: %1").arg(available));
    summaryRented->setText(QString("Rented: %1").arg(rented));
    summaryRevenue->setText(QString("Active Revenue: R%1").arg(rev, 0, 'f', 2));
}