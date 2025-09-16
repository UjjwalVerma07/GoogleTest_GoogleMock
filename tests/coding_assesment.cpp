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

//Question1- Write a test case to verify that a function int Add(int a,int b) returns the correct sum.
// Write a Google Test suite with:
// A test where both numbers are positive.
// A test where one number is negative.
// A test where both numbers are zero.


// int add(int a,int b){
//     return a+b;
// }
// TEST(AdditionTest,BotharePositive){
//     GTEST_SKIP()<<"Skipping this test for demostration purposes";
//      EXPECT_EQ(add(2,2),4);
//      EXPECT_EQ(add(3,4),7);
// }
// TEST(AdditionTest,OneNegative){
//     EXPECT_EQ(add(2,-2),0);
//     EXPECT_EQ(add(-8,1),-7);
// }
// TEST(AdditionTest,BothAreZero){
//     EXPECT_EQ(add(0,0),0);
// }

//Question2- Write a test case with the Test Fixture to test a class BankAccount;
class BankAccount {
public:
    BankAccount() : balance(0) {}
    void deposit(int amount) { balance += amount; }
    bool withdraw(int amount) {
        if (amount > balance) return false;
        balance -= amount;
        return true;
    }
    int getBalance() const { return balance; }
private:
    int balance;
};

class BankAccountTest:public ::testing::Test{
    protected:
    BankAccount account;
    void SetUp() override{
        cout<<"SetUp is Called"<<endl;
      account.deposit(100);
    }
    void TearDown()override{
        cout<<"Tear Down is Called"<<endl;
    }
};

TEST_F(BankAccountTest,DepositIncreasesBalance){
    account.deposit(50);
    EXPECT_EQ(account.getBalance(),150);
}

TEST_F(BankAccountTest,WithDrawWithSuffficentFunds){
    account.withdraw(20);
    EXPECT_EQ(account.getBalance(),80);
}

TEST_F(BankAccountTest,WithDrawInsuffcientFunds){
    EXPECT_FALSE(account.withdraw(300));
    EXPECT_EQ(account.getBalance(),100);
}


//Question3- Mock a class PaymentGateway with the method bool ProcessPayment(int amount)
class PaymentGateway {
public:
    virtual ~PaymentGateway() {}
    virtual bool ProcessPayment(int amount) = 0;
};

class Order {
    PaymentGateway* gateway;
public:
    Order(PaymentGateway* g) : gateway(g) {}
    bool Checkout(int amount) {
        return gateway->ProcessPayment(amount);
    }
};

class MockPaymentGateway:public PaymentGateway{
    public:
    MOCK_METHOD(bool,ProcessPayment,(int),(override));
};

TEST(OrderTest,CheckoutCallsProcessPayment){
    MockPaymentGateway mockGateway;
    Order order(&mockGateway);
    EXPECT_CALL(mockGateway,ProcessPayment(100)).Times(1).WillOnce(Return(true));
    bool result=order.Checkout(100); // method call
    EXPECT_TRUE(result);
}



//Question4- 
// Write a Google Mock test that verifies:
// Connect() is called before SaveRecord().
// If Connect() returns false, then SaveRecord() is never called.
// If Connect() succeeds, SaveRecord("Hello") is called and the result is returned.


// class Database {
// public:
//     virtual ~Database() {}
//     virtual bool Connect() = 0;
//     virtual bool SaveRecord(const std::string& data) = 0;
// };

// class DataService {
//     Database* db;
// public:
//     DataService(Database* d) : db(d) {}
//     bool SaveData(const std::string& data) {
//         if (!db->Connect()) return false;
//         return db->SaveRecord(data);
//     }
// };


// class MockDatabase:public Database{
//         public:
//         MOCK_METHOD(bool,Connect,(),(override));
//         MOCK_METHOD(bool,SaveRecord,(const string&data),(override));
// };

// TEST(DataServiceTest,ConnectFails_SaveRecordNotCalled){
//     MockDatabase mockDb;
//     DataService data_service(&mockDb);
    
//     EXPECT_CALL(mockDb,Connect()).Times(1).WillOnce(Return(false));
//     EXPECT_CALL(mockDb,SaveRecord(_)).Times(0);
//     EXPECT_FALSE(data_service.SaveData("Hello"));
// }

// TEST(DataServiceTest,ConnectSucceed_SaveRecordCalled){
//     MockDatabase mockDb;
//     DataService data_service(&mockDb);

//     EXPECT_CALL(mockDb,Connect()).Times(1).WillOnce(Return(true));
//     EXPECT_CALL(mockDb,SaveRecord("hello")).Times(1).WillOnce(Return(true));
//     EXPECT_TRUE(data_service.SaveData("Hello"));
// }


//Question5- Mock a class Calculator with methods int Add(int a,int b) and int Divide(int a,int b);
//Write a test case to verify that Divide throws an exception when dividing by zero and Add returns correct sum.
class Calculator {
public:
    virtual ~Calculator() {}
    virtual int Add(int a, int b) = 0;
    virtual int Divide(int a, int b) = 0; // throws std::runtime_error if b == 0
};

class MathClient {
    Calculator* calc;
public:
    MathClient(Calculator* c) : calc(c) {}

    int SafeDivide(int a, int b) {
        if (b == 0) return 0;   // handles zero safely
        return calc->Divide(a, b);
    }
};


class MockCalulator:public Calculator{
    public:
    MOCK_METHOD(int,Add,(int,int),(override));
    MOCK_METHOD(int,Divide,(int,int),(override));
};

TEST(DivideMock,DivisonTest){
      MockCalulator mock_calculator;
      MathClient client(&mock_calculator);
      EXPECT_CALL(mock_calculator,Divide(_,_)).Times(0);
      EXPECT_EQ(client.SafeDivide(5,0),0);
}

TEST(DivideMock,NormalDivision){
    MockCalulator mock_calculator;
    MathClient client(&mock_calculator);
    EXPECT_CALL(mock_calculator,Divide(20,5)).Times(1).WillOnce(Return(4));
    EXPECT_EQ(client.SafeDivide(20,5),4);
}


//Question6- Write a parameterized test case to test a function int SumPositive(const vector<int>&arr) that returns the sum of all positive integers in the input vector.
int SumPositive(const vector<int>&arr){
    int sum=0;
    for(auto ele:arr){
        if(ele>0){
            sum+=ele;
        }
    }
    return sum;
}

struct SumPositiveParams{
    vector<int>input;
    int expected_sum;
};

class SumPositiveTest:public::testing::TestWithParam<SumPositiveParams>{};

TEST_P(SumPositiveTest,SumPositive){
    const auto& params=GetParam();
    EXPECT_EQ(SumPositive(params.input),params.expected_sum);
}
INSTANTIATE_TEST_SUITE_P(SumPositiveTestSuite,SumPositiveTest,Values(
    SumPositiveParams{vector<int>{1,2,3,4,5},15},
    SumPositiveParams{vector<int>{-1,-2,-3,-4,-5},0}
));



TEST(SumPositive,PositiveNumbers){
    vector<int>arr={1,2,3,4,5};
    EXPECT_EQ(SumPositive(arr),15);
}

TEST(SumPositive,NegativeNumbers){
    vector<int>arr={-1,-2,-3,-4,-5};
    EXPECT_EQ(SumPositive(arr),0);
}


//Question7- Write a test case to Mock the Database class and test a UserService class that depends on the Database to fetch user data.
class Database {
public:
    virtual ~Database(){} ;
    virtual bool Connect(const std::string& uri) = 0;
    virtual int GetUserAge(const std::string& username) = 0;
};


class UserService {
    Database* db;
public:
    UserService(Database* database) : db(database) {}

    std::string GetUserCategory(const std::string& username) {
        if (!db->Connect("db://local")) {
            return "DB_ERROR";
        }
        int age = db->GetUserAge(username);
        if (age < 18) return "MINOR";
        else if (age < 60) return "ADULT";
        return "SENIOR";
    }
};

class MockDatabase:public Database{
    public:
    MOCK_METHOD(bool,Connect,(const string& uri),(override));
    MOCK_METHOD(int ,GetUserAge,(const string& username),(override));
};

TEST(UserServiceTest,ReturnsDBErrorWhenConnectFails){
    MockDatabase mock_database;
    UserService user_service(&mock_database);
    EXPECT_CALL(mock_database,Connect(_)).WillOnce(Return(false));
    EXPECT_EQ(user_service.GetUserCategory("alice"),"DB_ERROR");

}
TEST(UserServiceTest,ReturnsMinorWhenAgeLessThan18){
    MockDatabase mock_database;
    UserService user_service(&mock_database);
    EXPECT_CALL(mock_database,Connect(_)).WillOnce(Return(false));
    EXPECT_CALL(mock_database,GetUserAge("bob")).WillOnce(Return(15));
    EXPECT_EQ(user_service.GetUserCategory("bob"),"MINOR");
}

//Question8- Write a test case to verify that a function void selectionSort correctly sorts a vector of integers using the parametrized order and that function uses the custom TestNameGenerator to generate test names based on input parameters.

void selectionSort(vector<int>&arr){
    int n=arr.size();
    for(int i=0;i<n-1;i++){
        for(int j=i+1;j<n;j++){
            if(arr[i]>arr[j]){
                int temp=arr[i];
                arr[i]=arr[j];
                arr[j]=temp;
            }
        }
    }
}
map<string,vector<int>>input_map={
    {"Empty",{}},
    {"SingleElement",{42}},
    {"ReverseVector",{5,4,3,2,1}},
    {"SmallVector",{5,3,1,77}},
    {"Duplicates",{4,2,4,2,4,2}}
};
class SelectionSortTest:public::testing::TestWithParam<pair<string,vector<int>>>{};
TEST_P(SelectionSortTest,SortsCorrectly){
   auto param=GetParam();
   auto input=param.second;
   auto expected=input;
   sort(input.begin(),input.end());
   selectionSort(param.second);
   EXPECT_EQ(input,expected);
}

string TestNameGenerator(const ::testing::TestParamInfo<pair<string,vector<int>>>&info){
     return info.param.first;
}

INSTANTIATE_TEST_SUITE_P(SelectionSortTestSuite,SelectionSortTest,ValuesIn(vector<pair<string,vector<int>>>(input_map.begin(),input_map.end())),TestNameGenerator);



//Question9- Write a test case to demonstrate the use of Typed Tests in Google Test to test different implementations of a function int FindMax(const vector<int>&arr) that finds the maximum element in a vector of integers.
//The interface for the library;
class MyLib {
 public:
  virtual ~MyLib() {}
  // Finds the max element in a vector
  virtual int FindMax(const std::vector<int>& inputs) const = 0;
};
//-----------------------------------------------------------------------------
// Iterative implementation.
//this is the Iterative Implementation of MyLib
class MyLibIterative : public MyLib {
 public:
  // Finds the max element in a vector
  virtual int FindMax(const std::vector<int>& inputs) const override {
    if (inputs.size() == 0) {
      return -1;
    }

    int result = std::numeric_limits<int>::min();
    for (auto n : inputs) {
      if (n > result) {
        result = n;
      }
    }
    return result;
  }
};

class MyLibRecursive : public MyLib {
 public:
  // Finds the max element in a vector

  virtual int FindMax(const std::vector<int>& inputs) const override {
    if (inputs.size() == 0) {
      return -1;
    }
    return FindMaxRecursiveAux(inputs, 0, inputs.size() - 1);
  }

 private:
  int FindMaxRecursiveAux(const std::vector<int>& inputs, int left,
                          int right) const {
    if (left >= right) {
      return inputs[left];
    }
    int mid = (right + left) / 2;
    return std::max(FindMaxRecursiveAux(inputs, left, mid),
                    FindMaxRecursiveAux(inputs, mid + 1, right));
  }
};

template <class T>
class MyLibTest:public testing::Test{
    public:
    T lib_;
};
using testing::Types;
typedef Types<MyLibIterative,MyLibRecursive> Implementations;

TYPED_TEST_SUITE(MyLibTest,Implementations);
TYPED_TEST(MyLibTest,FindMaxEmptyVector){
    vector<int>input={};
  EXPECT_EQ(this->lib_.FindMax(input),-1);
}


