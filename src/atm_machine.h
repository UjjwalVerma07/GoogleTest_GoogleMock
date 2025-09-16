#ifndef TESTS_GMOCK_SIMPLE_BANKSERVER_ATM_MACHINE
#define TESTS_GMOCK_SIMPLE_BANKSERVER_ATM_MACHINE
#include "bank_server.h"
class AtmMachine{
      BankServer* bankserver_;
      public:
      AtmMachine(BankServer* bankserver_){
        this->bankserver_=bankserver_;
      }
      bool Withdraw(int account_number,int value){
        bool result=false;
        bankserver_->Connect();
        auto available_balance=bankserver_->GetBalance(account_number);
        if(available_balance>=value){
            bankserver_->Debit(account_number,value);
            result=true;
        }
        bankserver_->Disconnect();
        return result;
      }
      void test(){
        
      }
};
#endif