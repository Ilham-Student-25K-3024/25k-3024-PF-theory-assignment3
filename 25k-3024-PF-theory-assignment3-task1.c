#include <stdio.h>

// Recursive function to calculate repayment and print schedule
double calculateRepayment(double loan, double interestRate, int years, double installment) {
    if (loan <= 0 || years == 0) {
        // Base case: loan fully repaid or no years remaining
        return 0;
    }

    // Apply interest for this year
    double interest = loan * interestRate / 100;
    loan += interest;

    // Pay installment (or remaining loan if smaller)
    double payment = (loan < installment) ? loan : installment;
    loan -= payment;

    // Print this year's repayment
    printf("Year %d: Remaining loan = %.2lf, Paid = %.2lf\n", years, loan, payment);

    // Recursive call for remaining years
    return payment + calculateRepayment(loan, interestRate, years - 1, installment);
}

int main() {
    double loan = 100000;
    double interestRate = 5; // yearly interest %
    int years = 3;
    double installment = 35000; // fixed annual installment

    printf("Loan Repayment Schedule:\n");
    double totalRepayment = calculateRepayment(loan, interestRate, years, installment);

    printf("Total repayment over %d years = %.2lf\n", years, totalRepayment);

    return 0;
}

