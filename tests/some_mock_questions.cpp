# include<gtest/gtest.h>
#include <vector>
#include <stdexcept>
#include <iostream>
#include <gmock/gmock.h>
#include <optional>
#include <variant>
#include <list>
#include "bank_server.h"
#include "atm_machine.h"

using namespace std;
using namespace testing;



class MockBankServer:public BankServer{
    public:
   MOCK_METHOD(void,Connect,(),(override));
   MOCK_METHOD(void ,Disconnect,(),(override));
   MOCK_METHOD(void,Credit,(int,int),(override));
   MOCK_METHOD(void,Debit,(int,int),(override));
   MOCK_METHOD(int,GetBalance,(int),(const,override));
   MOCK_METHOD(bool,DoubleTransaction,(int,int,int),(override));  
};

//This is was the Case for Mock on Virtual Classes

TEST(AtmMachine,OnCallWithZero){
    MockBankServer mock_bank_server;
    AtmMachine atm_machine(&mock_bank_server);

    //Here we havent specified what should happen so default value will be returned which means the Unspecified case will occur

    bool withdraw_result=atm_machine.Withdraw(1234,1000);
    EXPECT_FALSE(withdraw_result);
}
TEST(AtmMachine,CanWithdrawSimple){
    //Arrange;
    MockBankServer mock_bank_server;
    const int account_number=1234;
    const int withdraw_value=1000;

    ON_CALL(mock_bank_server,GetBalance(account_number)).WillByDefault(Return(2000));
    AtmMachine atm_machine(&mock_bank_server);

    //Act
    bool withdraw_result=atm_machine.Withdraw(account_number,withdraw_value);
    EXPECT_TRUE(withdraw_result);

}

TEST(AtmMachine,CanWithdrawZero){
    //Arrange;
    MockBankServer mock_bank_server;
    const int account_number=1234;
    const int withdraw_value=1000;

    ON_CALL(mock_bank_server,Connect()).WillByDefault(Return());
    ON_CALL(mock_bank_server,GetBalance(account_number)).WillByDefault(Return(0));
    ON_CALL(mock_bank_server,Debit).WillByDefault(Return());
    ON_CALL(mock_bank_server,Disconnect).WillByDefault(Return());

    AtmMachine atm_machine(&mock_bank_server);

    //Act
    bool withdraw=atm_machine.Withdraw(account_number,withdraw_value);
    EXPECT_FALSE(withdraw);

}

TEST(AtmMachine,OnCallWithOneFunctionSpecified){
    const int account_number=1234;
    const int withdraw_value=1000;
    MockBankServer mock_bank_server;
    //All Default Values;
    ON_CALL(mock_bank_server,Connect).WillByDefault(Return()); //This was the void funtion;
    ON_CALL(mock_bank_server,Disconnect).WillByDefault(Return());//This was also the void Function;
    ON_CALL(mock_bank_server,Debit).WillByDefault(Return());//This was also teh void function;
    ON_CALL(mock_bank_server,Credit).WillByDefault(Return());//This was also the void function;
    ON_CALL(mock_bank_server,GetBalance(account_number)).WillByDefault(Return(2000));//As teh return value was the int;
    
    AtmMachine atm_machine(&mock_bank_server);
    bool withdraw=atm_machine.Withdraw(account_number,withdraw_value);
    EXPECT_FALSE(withdraw);
}

TEST(AtmMachine,OnCallWithTwoFunctionSpecifiedTwice){
    const int account_number=1234;
    const int withdraw_value=1000;

    MockBankServer mock_bank_server;
    ON_CALL(mock_bank_server,Connect).WillByDefault(Return()); //This was the void function;
    ON_CALL(mock_bank_server,Disconnect).WillByDefault(Return()); //This was the void function;
    ON_CALL(mock_bank_server,Debit).WillByDefault(Return()); //This was the void functin;
    ON_CALL(mock_bank_server,Credit).WillByDefault(Return());//This was the void function;
    ON_CALL(mock_bank_server,GetBalance).WillByDefault(Return(2000));
    ON_CALL(mock_bank_server,GetBalance(account_number)).WillByDefault(Return(1));//This was the default value;



      AtmMachine atm_machine(&mock_bank_server);
  bool withdraw_result1 = atm_machine.Withdraw(account_number, withdraw_value);
  bool withdraw_result2 =
      atm_machine.Withdraw(account_number + 1, withdraw_value);

  // Assert
  EXPECT_FALSE(withdraw_result1);
  EXPECT_TRUE(withdraw_result2);
}

TEST(AtmMachine,CanWithdrawWithSimpleWildCardMatcher){
    //Arrange;
    const int account_number=1234;
    const int withdraw_value=1000;

    MockBankServer mock_bank_server;
    ON_CALL(mock_bank_server,GetBalance(_)).WillByDefault(Return(2000));
    ON_CALL(mock_bank_server,GetBalance(Gt(1000))).WillByDefault(Return(2000));
    ON_CALL(mock_bank_server,GetBalance(testing::AllOf(Gt(1000),Lt(2000)))).WillByDefault(Return(2000));

    ON_CALL(mock_bank_server, DoubleTransaction(_, _, _))
      .With(AllOf(Args<0, 1>(Gt()), Args<1, 2>(Gt())))
      .WillByDefault(Return(true));
    

    AtmMachine atm_machine(&mock_bank_server);
    bool withdraw=atm_machine.Withdraw(account_number,withdraw_value);
    EXPECT_TRUE(withdraw);
    
}


TEST(AtmMachine,CanWithdrawSimpleExpectations){
    //Arrange;
    const int account_number=1234;
    const int withdraw_value=1000;
    MockBankServer mock_bank_server;
  
    //Expectations;
    EXPECT_CALL(mock_bank_server,GetBalance(account_number)).Times(AtLeast(1)).WillRepeatedly(Return(2000));

    //Act
    AtmMachine atm_machine=(&mock_bank_server);
    bool withdraw=atm_machine.Withdraw(account_number,withdraw_value);

    //Assert;
    EXPECT_TRUE(withdraw);
}

TEST(AtmMachine,CanWithdrawSpecifyTimes){
    //Arrange;
    const int acccount_number=1234;
    const int withdraw_value=1000;
    MockBankServer mock_bank_server;
    EXPECT_CALL(mock_bank_server,GetBalance(acccount_number)).Times(1).WillOnce(Return(2000));
    
    AtmMachine atm_machine(&mock_bank_server);
    bool withdraw=atm_machine.Withdraw(acccount_number,withdraw_value);
    EXPECT_TRUE(withdraw);
}


//Cardinality
//will once return 2000 at first run 
//then in next run it will return 0 as it is by default value;
TEST(AtmMachine,CanWithdrawSpecifyTimeReturnOnce){
    const int account_number=1234;
    const int withdraw_value=1000;
    MockBankServer mock_bank_server;
    EXPECT_CALL(mock_bank_server,GetBalance(account_number)).Times(AtMost(10)).WillOnce(Return(2000));

    AtmMachine atm_machine(&mock_bank_server);
    bool withdraw1=atm_machine.Withdraw(account_number,withdraw_value);
    bool withdraw2=atm_machine.Withdraw(account_number,withdraw_value);
    EXPECT_TRUE(withdraw1);
    EXPECT_FALSE(withdraw2);
}

TEST(AtmMachine,CanWithDrawSpecityTimesReturnTwice){
    const int account_number=1234;
    const int withdraw_value=1000;
    MockBankServer mock_bank_server;
    EXPECT_CALL(mock_bank_server,GetBalance(account_number)).Times(AtMost(10)).WillOnce(Return(2000)).WillOnce(Return(3000));
    AtmMachine atm_machine(&mock_bank_server);
    bool withdraw1=atm_machine.Withdraw(account_number,withdraw_value);
    bool withdraw2=atm_machine.Withdraw(account_number,withdraw_value);
    EXPECT_TRUE(withdraw1);
    EXPECT_TRUE(withdraw2);
}


TEST(AtmMachine,CanWithdrawSpecifyRepeatedly){
    const int account_number=1234;
    const int withdraw_value=1000;
    MockBankServer mock_bank_server;
    EXPECT_CALL(mock_bank_server,GetBalance(account_number)).Times(AtMost(10)).WillOnce(Return(2000)).WillRepeatedly(Return(3000));
    AtmMachine atm_machine(&mock_bank_server);
    bool withdraw1=atm_machine.Withdraw(account_number,withdraw_value);
    bool withdraw2=atm_machine.Withdraw(account_number,withdraw_value);
    EXPECT_TRUE(withdraw1);
    EXPECT_TRUE(withdraw2);
}


TEST(AtmMachine,CanWithdrawNoCardinality){
    const int account_number=1234;
    const int withdraw_value=1000;
    MockBankServer mock_bank_server;
    EXPECT_CALL(mock_bank_server,GetBalance(account_number)).WillRepeatedly(Return(2000));
  AtmMachine atm_machine(&mock_bank_server);
      bool withdraw_result1 = atm_machine.Withdraw(account_number, withdraw_value);
  bool withdraw_result2 = atm_machine.Withdraw(account_number, withdraw_value);

  // Assert
  EXPECT_TRUE(withdraw_result1);
  EXPECT_TRUE(withdraw_result2);
}

TEST(AtmMachine, DISABLED_CanWithdrawNoCardinality_noWillRepeatedly) {
  // Arrange
  const int account_number = 1234;
  const int withdraw_value = 1000;
  NiceMock<MockBankServer> mock_bankserver;

  // Expectations
  EXPECT_CALL(mock_bankserver, GetBalance(account_number));

  // Act
  AtmMachine atm_machine(&mock_bankserver);
  bool withdraw_result1 = atm_machine.Withdraw(account_number, withdraw_value);
  bool withdraw_result2 = atm_machine.Withdraw(account_number, withdraw_value);

  // Assert
  EXPECT_FALSE(withdraw_result1);
  EXPECT_FALSE(withdraw_result2);
}


TEST(AtmMachine, DISABLED_CanWithdrawNoCardinality_noWillRepeatedly_WillOnce) {
  // Arrange
  const int account_number = 1234;
  const int withdraw_value = 1000;
  NiceMock<MockBankServer> mock_bankserver;

  // Expectations
  EXPECT_CALL(mock_bankserver, GetBalance(account_number))
      .WillOnce(Return(1000));

  // Act
  AtmMachine atm_machine(&mock_bankserver);
  bool withdraw_result1 = atm_machine.Withdraw(account_number, withdraw_value);
  bool withdraw_result2 = atm_machine.Withdraw(account_number, withdraw_value);

  // Assert
  EXPECT_TRUE(withdraw_result1);
  EXPECT_FALSE(withdraw_result2);
}


TEST(AtmMachine, CanWithdrawDisallowSomeCalls) {
  // Arrange
  const int account_number = 1234;
  NiceMock<MockBankServer> mock_bankserver;

  // Expectations
  EXPECT_CALL(mock_bankserver, GetBalance(account_number))
      .Times(1)
      .WillOnce(Return(0));

  EXPECT_CALL(mock_bankserver, Debit(_, _)).Times(0);

  // Act
  AtmMachine atm_machine(&mock_bankserver);
  bool withdraw_result = atm_machine.Withdraw(account_number, 1000);

  // Assert
  EXPECT_FALSE(withdraw_result);
}


//Enforcing the Order of Calls;
//Enforcing Partial Order;
TEST(AtmMachine,CanWithdrawExpectInAnyOrder){

    //This will run in any order;
    MockBankServer mock_bank_server;
    EXPECT_CALL(mock_bank_server,GetBalance(_)).Times(1).WillOnce(Return(2000));
    EXPECT_CALL(mock_bank_server,Connect()).Times(1);
    EXPECT_CALL(mock_bank_server,Debit(_,_)).Times(1);
    EXPECT_CALL(mock_bank_server,Disconnect()).Times(1);

    //Act
    AtmMachine atm_machine(&mock_bank_server);
    bool withdraw=atm_machine.Withdraw(1234,1000);
    EXPECT_TRUE(withdraw);
}

TEST(AtmMachine,CanWithdrawForceSequence){
    InSequence seq;
    MockBankServer mock_bank_server;
    //Sequence should be maintained
    EXPECT_CALL(mock_bank_server,Connect()).Times(1);
    EXPECT_CALL(mock_bank_server,GetBalance(_)).Times(1).WillOnce(Return(2000));
    EXPECT_CALL(mock_bank_server,Debit(_,_)).Times(1);
    EXPECT_CALL(mock_bank_server,Disconnect()).Times(1);
    // EXPECT_CALL(mock_bank_server,Connect()).Times(1);

    AtmMachine atm_machine(&mock_bank_server);
    bool withdraw=atm_machine.Withdraw(1234,1000);
    EXPECT_TRUE(withdraw);
}

TEST(AtmMachine,CanWithdrawForceSequenceOnCalls){
    MockBankServer mock_bank_server;
    {
        InSequence seq;
        EXPECT_CALL(mock_bank_server,Connect()).Times(1);
        EXPECT_CALL(mock_bank_server,GetBalance(_)).Times(1).WillOnce(Return(2000));
    }

    {
        InSequence seq;
        EXPECT_CALL(mock_bank_server,Debit(_,_)).Times(1);
        EXPECT_CALL(mock_bank_server,Disconnect()).Times(1);
    }

    AtmMachine atm_machine(&mock_bank_server);
    bool withdraw=atm_machine.Withdraw(1234,1000);
    EXPECT_TRUE(withdraw);
}

//Checks if Connnect is Called before Disconnnect
TEST(AtmMachine,CanWithdrawExpectOrderPartialOrderUsingSequence){
    Sequence s1,s2;
    //Arrange;
    MockBankServer mock_bank_server;

    //Expectations;
    EXPECT_CALL(mock_bank_server,Connect()).Times(1).InSequence(s1);
    EXPECT_CALL(mock_bank_server,Debit(_,_)).Times(1);
    EXPECT_CALL(mock_bank_server,GetBalance(_)).Times(1).WillOnce(Return(2000));
    EXPECT_CALL(mock_bank_server,Disconnect()).Times(1).InSequence(s1);

    AtmMachine atm_machine(&mock_bank_server);
    bool withdraw=atm_machine.Withdraw(1234,1000);
    EXPECT_TRUE(withdraw);
}

//Enforcing the PartialOrder using the EXPECTATION and using After

TEST(AtmMachine,CanWithdrawExcepForceParialOrderWithAfter){
    MockBankServer mock_bank_server;
    Expectation e_connect=EXPECT_CALL(mock_bank_server,Connect()).Times(1);
    Expectation e_debit=EXPECT_CALL(mock_bank_server,Debit(_,_)).Times(1);

    EXPECT_CALL(mock_bank_server,Disconnect()).Times(1).After(e_connect,e_debit);
    EXPECT_CALL(mock_bank_server,GetBalance(_)).Times(1).WillOnce(Return(2000));

    AtmMachine atm_machine(&mock_bank_server);
    bool withdraw_result=atm_machine.Withdraw(1234,1000);
    EXPECT_TRUE(withdraw_result);
}

TEST(AtmMachine,CanWithdrawRetunRoundRobin){
    const int account_number=1234;
    const int withdraw_value=1000;
    MockBankServer mock_bank_server;
    EXPECT_CALL(mock_bank_server,GetBalance(account_number)).Times(3).WillRepeatedly(ReturnRoundRobin({2000,3000,4000}));
    AtmMachine atm_machine(&mock_bank_server);
    bool withdraw_result=true;
    for(int i=0;i<3;i++){
        withdraw_result=withdraw_result && atm_machine.Withdraw(account_number,withdraw_result);
    }
    EXPECT_TRUE(withdraw_result);
}


TEST(AtmMachine,CanWithdrawReturnArg){
    const int account_number=1234;
    const int withdraw_value=1000;

    MockBankServer mock_bank_server;
    EXPECT_CALL(mock_bank_server,GetBalance(account_number)).Times(3).WillRepeatedly(ReturnArg<0>());

    AtmMachine atm_machine(&mock_bank_server);
    bool withdraw_result=true;
    for(int i=0;i<3;i++){
        withdraw_result=withdraw_result && atm_machine.Withdraw(account_number,withdraw_value);
    }
    EXPECT_TRUE(withdraw_result);
}


TEST(AtmMachine,CanWithdrawReturnMultiple){
    const int account_number=1234;
    const int withdraw_value=1000;
    int current_balance=10000;
    int *ptr=&current_balance;
    MockBankServer mock_bank_server;
    EXPECT_CALL(mock_bank_server,Connect()).WillRepeatedly(Return());

    EXPECT_CALL(mock_bank_server,GetBalance(account_number)).WillOnce(ReturnPointee(ptr)).WillOnce(ReturnArg<0>()).WillRepeatedly(Return(current_balance));
    EXPECT_CALL(mock_bank_server,Disconnect()).WillRepeatedly(DoDefault());

    AtmMachine atm_machine(&mock_bank_server);
    bool withdraw_result=true;
    for(int i=0;i<10;i++){
        withdraw_result=withdraw_result && atm_machine.Withdraw(account_number,withdraw_value);
    }
    EXPECT_TRUE(withdraw_result);
}

class InvalidValueException:public virtual std::exception{
    public:
    const char* what() const noexcept override { return "Invalid value"; };
};

TEST(AtmMachine,CanWithdrawSideEffect){
    bool done=false;
    int account_number;
    int value;
    MockBankServer mock_bank_server;
    EXPECT_CALL(mock_bank_server,Debit(_,_)).Times(1).WillOnce(DoAll(SaveArg<0>(&account_number),SaveArg<1>(&value)));
    EXPECT_CALL(mock_bank_server,Disconnect()).Times(1).WillOnce(Assign(&done,true));

    EXPECT_CALL(mock_bank_server,GetBalance(1234)).Times(1).WillOnce(Return(1000));
    AtmMachine atm_machine(&mock_bank_server);
    bool withdraw_result=atm_machine.Withdraw(1234,1000);

    EXPECT_TRUE(withdraw_result);
    EXPECT_TRUE(done);
    EXPECT_EQ(account_number,1234);
    EXPECT_EQ(value,1000);
}

TEST(AtmMachine,CanWithdrawSideEffectErrno){
    MockBankServer mock_bank_server;
    errno=0;
    EXPECT_CALL(mock_bank_server,GetBalance(4567)).Times(1).WillOnce(SetErrnoAndReturn(EINVAL,0));

  // Act
  AtmMachine atm_machine(&mock_bank_server);
  bool withdraw_result = atm_machine.Withdraw(4567, 1000);

  // Assert
  EXPECT_FALSE(withdraw_result);
  EXPECT_EQ(errno, EINVAL);
}


TEST(AtmMachine, ThrowException) {
  // Arrange
  const int account_number = 1234;
  const int withdraw_value = 1000;
  MockBankServer mock_bank_server;

  // Expectations
  EXPECT_CALL(mock_bank_server, Connect())
      .WillRepeatedly(Throw(InvalidValueException()));

  // Act and Assert
  AtmMachine atm_machine(&mock_bank_server);

  EXPECT_THROW(atm_machine.Withdraw(account_number, withdraw_value),
               InvalidValueException);

  EXPECT_THAT([&]() { atm_machine.Withdraw(account_number, withdraw_value); },
              Throws<InvalidValueException>());

  EXPECT_THAT([&]() { atm_machine.Withdraw(account_number, withdraw_value); },
              ThrowsMessage<InvalidValueException>(StrEq("Invalid value")));
}

void PrintHello(){
    cout<<"Hello"<<endl;
}

double Square(double x){
    return x*x;
}

int Sum(int x,int y){return x+y;}
int Return10000(){return 10000;}

class Helper {
public:
  static int ComplexJobSingleParameter(int x) { return (x * x); }
  static int ComplexJobMultiParameter(int x, int y, int z) {
    return (x * y * z);
  }
};

TEST(AtmMachine,CanWithdrawWithMultipleInvoke){
    const int account_number=1234;
    const int withdraw_value=1000;
    const int number_of_calls=11;

    NiceMock<MockBankServer> mock_bank_server;
    EXPECT_CALL(mock_bank_server,GetBalance(account_number)).Times(number_of_calls)
    .WillOnce(Invoke(Square))
    .WillOnce(Square)
    .WillOnce(DoAll(InvokeWithoutArgs(PrintHello),Return(1000)))
    .WillOnce([](int n){return Square(n);}) //In this way we call the lambda function;
    .WillOnce([](int n){return Sum(n,1000);}) //This is also a way to call the lambda function;
    .WillOnce(Return10000)
    .WillRepeatedly(Return(Return10000()));


    EXPECT_CALL(mock_bank_server,Debit(account_number,withdraw_value)).
    WillRepeatedly(Invoke([](int a,int w){
        cout<<"a: "<<a<<" "<<"w: "<<w<<endl;
    }));

    AtmMachine atm_machine(&mock_bank_server);
    bool withdraw_result=true;
    for(int i=0;i<number_of_calls;i++){
        withdraw_result=withdraw_result && atm_machine.Withdraw(account_number,withdraw_value);
    }

    EXPECT_TRUE(withdraw_result);
}















