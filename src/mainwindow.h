#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QDoubleSpinBox>
#include <QSpinBox>
#include <QPushButton>
#include <QLabel>
#include <QTableWidget>
#include "emicalculator.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void calculateEMI();
    void resetForm();

private:
    void setupUI();
    void createConnections();

    QDoubleSpinBox *principalSpinBox;
    QDoubleSpinBox *rateSpinBox;
    QSpinBox *tenureSpinBox;
    QPushButton *calculateBtn;
    QPushButton *resetBtn;
    QLabel *emiResultLabel;
    QLabel *totalAmountLabel;
    QLabel *totalInterestLabel;
    QTableWidget *amortizationTable;

    EMICalculator calculator;
};

#endif // MAINWINDOW_H
