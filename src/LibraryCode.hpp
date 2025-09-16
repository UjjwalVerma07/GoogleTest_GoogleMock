// #pragma once

// class Account{
//     public:
//     Account();
//     void deposit(double sum);
//     void withdraw(double sum);
//     double getBalance() const;
//     void transfer(Account &to ,double sum);
//     private :
//     double mBalance;
// };
//in header file you declare the variables and functions in advance;

#pragma once
class Account{
    public:
    Account();
    void deposit(double sum);
    void withdraw(double sum);
    double getBalance() const;
    void transfer(Account &to,double sum);
    private:
    double mBalance;
};