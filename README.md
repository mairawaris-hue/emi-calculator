# EMI Calculator

A professional Qt-based Equated Monthly Installment (EMI) calculator with a user-friendly GUI.

## Features

✨ **Core Functionality:**
- Calculate monthly EMI based on principal, annual interest rate, and tenure
- Display total amount payable and total interest paid
- Interactive amortization schedule showing first 12 months breakdown

🎨 **User Interface:**
- Clean and intuitive Qt Widgets interface
- Input validation
- Real-time calculations
- Color-coded results for easy reading

📊 **Amortization Schedule:**
- Month number
- Monthly EMI amount
- Principal component
- Interest component
- Remaining balance

## Formula Used

```
EMI = P × [r(1+r)^n] / [(1+r)^n - 1]
```

Where:
- **P** = Principal (Loan Amount)
- **r** = Monthly Interest Rate (Annual Rate / 12 / 100)
- **n** = Number of Months (Tenure in Years × 12)

## Build Instructions

### Prerequisites
- Qt 6.0 or higher
- CMake 3.16 or higher
- C++ compiler (C++17 or higher)

### Building

```bash
mkdir build
cd build
cmake ..
make
./emi-calculator
```

### Alternative (Using qmake)

If you prefer qmake instead of CMake, create a `.pro` file:

```pro
QT += core gui widgets
CONFIG += c++17

TARGET = emi-calculator
TEMPLATE = app

SOURCES += \
    src/main.cpp \
    src/mainwindow.cpp \
    src/emicalculator.cpp

HEADERS += \
    src/mainwindow.h \
    src/emicalculator.h
```

Then build with:
```bash
qmake
make
./emi-calculator
```

## Usage

1. Enter the **Principal Amount** (loan amount in ₹)
2. Enter the **Annual Interest Rate** (%)
3. Enter the **Tenure** (in years)
4. Click **Calculate EMI** to see results
5. View the **Amortization Schedule** to see the breakdown
6. Click **Reset** to clear all fields

## Project Structure

```
emi-calculator/
├── src/
│   ├── main.cpp              # Application entry point
│   ├── mainwindow.h          # Main window header
│   ├── mainwindow.cpp        # Main window implementation
│   ├── emicalculator.h       # EMI calculation header
│   └── emicalculator.cpp     # EMI calculation implementation
├── CMakeLists.txt            # CMake build configuration
└── README.md                 # This file
```

## Example

**Input:**
- Principal: ₹5,00,000
- Annual Interest Rate: 8.5%
- Tenure: 10 years

**Output:**
- Monthly EMI: ₹6,079.15
- Total Amount: ₹7,29,498.00
- Total Interest: ₹2,29,498.00

## License

This project is open source and available for personal use.

## Author

Created by mairawaris-hue
