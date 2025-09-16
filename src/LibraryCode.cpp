// #include "LibraryCode.hpp"
// #include <stdexcept>
// using namespace std;
// Account::Account(){
//     mBalance=0;
// }

// void Account::deposit(double sum){
//     mBalance+=sum;
// }

// void Account::withdraw(double sum){
//     if(mBalance<sum){
//         throw runtime_error("Insufficent Funds");
//     }
//      mBalance-=sum;
// }

// double Account::getBalance()const{
//     return mBalance;
// }

// void Account::transfer(Account &to,double sum){
//     withdraw(sum);
//     to.deposit(sum);
// }

#include "LibraryCode.hpp"
#include <stdexcept>
using namespace std;
Account::Account(){
    mBalance=0;
}
void Account::deposit(double sum){
    mBalance+=sum;
}

void Account::withdraw(double sum){
    if(mBalance<sum){
        throw runtime_error("Insufficient Funds");
    }
    mBalance-=sum;
}

double Account::getBalance()const{
    return mBalance;
}

void Account::transfer(Account& to,double sum){
    withdraw(sum);
    to.deposit(sum);
}