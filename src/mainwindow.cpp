#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QHeaderView>
#include <iomanip>
#include <sstream>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent) {
    setWindowTitle("EMI Calculator");
    setGeometry(100, 100, 900, 700);
    setupUI();
    createConnections();
}

MainWindow::~MainWindow() {}

void MainWindow::setupUI() {
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);

    // Input Group
    QGroupBox *inputGroup = new QGroupBox("Loan Details", this);
    QVBoxLayout *inputLayout = new QVBoxLayout(inputGroup);

    // Principal Amount
    QHBoxLayout *principalLayout = new QHBoxLayout();
    principalLayout->addWidget(new QLabel("Principal Amount (₹):"));
    principalSpinBox = new QDoubleSpinBox();
    principalSpinBox->setRange(0, 10000000);
    principalSpinBox->setValue(500000);
    principalSpinBox->setSingleStep(10000);
    principalLayout->addWidget(principalSpinBox);
    principalLayout->addStretch();
    inputLayout->addLayout(principalLayout);

    // Interest Rate
    QHBoxLayout *rateLayout = new QHBoxLayout();
    rateLayout->addWidget(new QLabel("Annual Interest Rate (%):"));
    rateSpinBox = new QDoubleSpinBox();
    rateSpinBox->setRange(0, 30);
    rateSpinBox->setValue(8.5);
    rateSpinBox->setSingleStep(0.1);
    rateSpinBox->setDecimals(2);
    rateLayout->addWidget(rateSpinBox);
    rateLayout->addStretch();
    inputLayout->addLayout(rateLayout);

    // Tenure
    QHBoxLayout *tenureLayout = new QHBoxLayout();
    tenureLayout->addWidget(new QLabel("Tenure (Years):"));
    tenureSpinBox = new QSpinBox();
    tenureSpinBox->setRange(1, 40);
    tenureSpinBox->setValue(10);
    tenureSpinBox->setSingleStep(1);
    tenureLayout->addWidget(tenureSpinBox);
    tenureLayout->addStretch();
    inputLayout->addLayout(tenureLayout);

    mainLayout->addWidget(inputGroup);

    // Button Group
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    calculateBtn = new QPushButton("Calculate EMI");
    resetBtn = new QPushButton("Reset");
    buttonLayout->addWidget(calculateBtn);
    buttonLayout->addWidget(resetBtn);
    mainLayout->addLayout(buttonLayout);

    // Results Group
    QGroupBox *resultsGroup = new QGroupBox("Results", this);
    QVBoxLayout *resultsLayout = new QVBoxLayout(resultsGroup);

    QHBoxLayout *emiLayout = new QHBoxLayout();
    emiLayout->addWidget(new QLabel("Monthly EMI:"));
    emiResultLabel = new QLabel("₹ 0.00");
    emiResultLabel->setStyleSheet("font-weight: bold; font-size: 14px; color: #2196F3;");
    emiLayout->addWidget(emiResultLabel);
    emiLayout->addStretch();
    resultsLayout->addLayout(emiLayout);

    QHBoxLayout *totalLayout = new QHBoxLayout();
    totalLayout->addWidget(new QLabel("Total Amount Payable:"));
    totalAmountLabel = new QLabel("₹ 0.00");
    totalAmountLabel->setStyleSheet("font-weight: bold; font-size: 14px; color: #4CAF50;");
    totalLayout->addWidget(totalAmountLabel);
    totalLayout->addStretch();
    resultsLayout->addLayout(totalLayout);

    QHBoxLayout *interestLayout = new QHBoxLayout();
    interestLayout->addWidget(new QLabel("Total Interest Paid:"));
    totalInterestLabel = new QLabel("₹ 0.00");
    totalInterestLabel->setStyleSheet("font-weight: bold; font-size: 14px; color: #FF9800;");
    interestLayout->addWidget(totalInterestLabel);
    interestLayout->addStretch();
    resultsLayout->addLayout(interestLayout);

    mainLayout->addWidget(resultsGroup);

    // Amortization Table
    QGroupBox *tableGroup = new QGroupBox("Amortization Schedule (First 12 Months)", this);
    QVBoxLayout *tableLayout = new QVBoxLayout(tableGroup);

    amortizationTable = new QTableWidget();
    amortizationTable->setColumnCount(5);
    amortizationTable->setHorizontalHeaderLabels({"Month", "EMI (₹)", "Principal (₹)", "Interest (₹)", "Balance (₹)"});
    amortizationTable->horizontalHeader()->setStretchLastSection(true);
    amortizationTable->setMaximumHeight(250);
    tableLayout->addWidget(amortizationTable);

    mainLayout->addWidget(tableGroup);

    centralWidget->setLayout(mainLayout);
}

void MainWindow::createConnections() {
    connect(calculateBtn, &QPushButton::clicked, this, &MainWindow::calculateEMI);
    connect(resetBtn, &QPushButton::clicked, this, &MainWindow::resetForm);
}

void MainWindow::calculateEMI() {
    double principal = principalSpinBox->value();
    double annualRate = rateSpinBox->value();
    int tenureYears = tenureSpinBox->value();

    if (principal <= 0 || annualRate < 0 || tenureYears <= 0) {
        emiResultLabel->setText("Invalid input");
        return;
    }

    double emi = calculator.calculateEMI(principal, annualRate, tenureYears);
    double totalAmount = calculator.getTotalAmount();
    double totalInterest = calculator.getTotalInterest();

    // Format and display results
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << "₹ " << emi;
    emiResultLabel->setText(QString::fromStdString(oss.str()));

    oss.str("");
    oss << std::fixed << std::setprecision(2) << "₹ " << totalAmount;
    totalAmountLabel->setText(QString::fromStdString(oss.str()));

    oss.str("");
    oss << std::fixed << std::setprecision(2) << "₹ " << totalInterest;
    totalInterestLabel->setText(QString::fromStdString(oss.str()));

    // Populate amortization table
    int months = tenureYears * 12;
    int tablRowsToShow = std::min(12, months);
    amortizationTable->setRowCount(tablRowsToShow);

    double balance = principal;
    double monthlyRate = annualRate / 12 / 100;

    for (int i = 0; i < tablRowsToShow; ++i) {
        double interestPayment = balance * monthlyRate;
        double principalPayment = emi - interestPayment;
        balance -= principalPayment;

        if (balance < 0) balance = 0;

        QTableWidgetItem *monthItem = new QTableWidgetItem(QString::number(i + 1));
        QTableWidgetItem *emiItem = new QTableWidgetItem(QString::number(emi, 'f', 2));
        QTableWidgetItem *principalItem = new QTableWidgetItem(QString::number(principalPayment, 'f', 2));
        QTableWidgetItem *interestItem = new QTableWidgetItem(QString::number(interestPayment, 'f', 2));
        QTableWidgetItem *balanceItem = new QTableWidgetItem(QString::number(balance, 'f', 2));

        amortizationTable->setItem(i, 0, monthItem);
        amortizationTable->setItem(i, 1, emiItem);
        amortizationTable->setItem(i, 2, principalItem);
        amortizationTable->setItem(i, 3, interestItem);
        amortizationTable->setItem(i, 4, balanceItem);
    }
}

void MainWindow::resetForm() {
    principalSpinBox->setValue(500000);
    rateSpinBox->setValue(8.5);
    tenureSpinBox->setValue(10);
    emiResultLabel->setText("₹ 0.00");
    totalAmountLabel->setText("₹ 0.00");
    totalInterestLabel->setText("₹ 0.00");
    amortizationTable->setRowCount(0);
}
