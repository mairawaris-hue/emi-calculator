#ifndef EMICALCULATOR_H
#define EMICALCULATOR_H

class EMICalculator {
public:
    EMICalculator();

    /**
     * Calculate EMI using the formula:
     * EMI = P × [r(1+r)^n] / [(1+r)^n - 1]
     * where P = Principal, r = monthly interest rate, n = number of months
     */
    double calculateEMI(double principal, double annualRatePercent, int tenureYears);

    double getTotalAmount() const { return totalAmount; }
    double getTotalInterest() const { return totalInterest; }

private:
    double totalAmount;
    double totalInterest;
};

#endif // EMICALCULATOR_H
