#ifndef TESTS_GMOCK_DEMO_BANKSERVER_ATM_MACHINE_TEMPLATE
#define TESTS_GMOCK_DEMO_BANKSERVER_ATM_MACHINE_TEMPLATE
template<class BankServer>
class AtmMachine{
    BankServer* bankserver_;
    public:
    AtmMachine(BankServer *bankserver_){
        this->bankserver_=bankserver_;
    }
    bool Withdraw(int account_number,int value){
         bool result=false;
         bankserver_.Connect();
         auto available_balance=bankserver_->GetBalance(account_number);
         cout<<"account_number: "<<account_number<<endl;
         cout<<"available_balance:"<<available_balance<<endl;
         if(available_balance>=value){
            bankserver_->Debit(account_number,value);
            result=true;
         }
         bankserver_.Disconnect();
         return result;
    }
};
#endif;