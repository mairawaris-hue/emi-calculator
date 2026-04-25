#include "emicalculator.h"
#include <cmath>

EMICalculator::EMICalculator() : totalAmount(0), totalInterest(0) {}

double EMICalculator::calculateEMI(double principal, double annualRatePercent, int tenureYears) {
    if (principal <= 0 || annualRatePercent < 0 || tenureYears <= 0) {
        return 0;
    }

    double monthlyRate = annualRatePercent / 12 / 100;
    int numberOfMonths = tenureYears * 12;

    double emi;

    if (monthlyRate == 0) {
        // Special case: if interest rate is 0
        emi = principal / numberOfMonths;
    } else {
        // EMI formula: P × [r(1+r)^n] / [(1+r)^n - 1]
        double numerator = principal * monthlyRate * std::pow(1 + monthlyRate, numberOfMonths);
        double denominator = std::pow(1 + monthlyRate, numberOfMonths) - 1;
        emi = numerator / denominator;
    }

    totalAmount = emi * numberOfMonths;
    totalInterest = totalAmount - principal;

    return emi;
}
