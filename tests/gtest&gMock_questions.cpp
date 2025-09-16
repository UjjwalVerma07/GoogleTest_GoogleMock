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

// Question1- Write a test case to verify that a function int Add(int a, int b) returns the correct sum.
int add(int a,int b){
    return a+b;
}
TEST(AdditionTest,BotharePositive){
    EXPECT_EQ(add(2,2),4);
    EXPECT_EQ(add(3,4),7);
}
TEST(AdditionTest,OneNegative){
    EXPECT_EQ(add(2,-2),0);
    EXPECT_EQ(add(-8,1),-7);
}

TEST(AdditionTest,BothAreZero){
    EXPECT_EQ(add(0,0),0);
}


// Question2- Test a function int Divide(int a, int b) to verify it throws an exception for division by zero.
int Divide(int a,int b){
    if(b==0){
        throw std::invalid_argument("Division by zero");
    }
    return a/b;
}

TEST(DivisonTest,NormalDivision){
    EXPECT_THROW(Divide(10,0),std::invalid_argument);
    EXPECT_NO_THROW(Divide(10,2));
    EXPECT_EQ(Divide(10,2),5);
}

// Question3- Write a parameterized test using TestWithParam to check if numbers are prime
bool isPrime(int n){
    if(n<=1) return false;
    for(int i=2;i*i<=n;i++){
        if(n%i==0)return false;
    }
    return true;
}

class PrimeTest:public::testing::TestWithParam<int>{};
TEST_P(PrimeTest,CheckPrime){
    int n=GetParam();
    if(n==2 || n==3 || n==5 || n==7){
        EXPECT_TRUE(isPrime(n));
    }
    else{
        EXPECT_FALSE(isPrime(n));
    }
}
// INSTANTIATE_TEST_SUITE_P(PrimeTestSuite,PrimeTest,Values(1,2,3,4,5,6,7,8,9,10));

// Use INSTANTIATE_TEST_SUITE_P to run the parameterized test with a list of inputs.
vector<int>input_numbers={1,2,3,4,5,6,7,8,9,10};

INSTANTIATE_TEST_SUITE_P(PrimeTestSuite,PrimeTest,ValuesIn(input_numbers));


// Question4- Test a function bool IsValidEmail(string) with valid and invalid emails using parameterized tests.
struct EmailParams{
    string email;
    bool is_valid;
};
class EmailValidatorTest:public::testing::TestWithParam<EmailParams>{};
bool IsValidEmail(const string&email){
    auto at_pos=email.find('@');
    auto dot_pos=email.find('.',at_pos);
    return at_pos!=string::npos && dot_pos!=string::npos && at_pos<dot_pos;
}

TEST_P(EmailValidatorTest, ValidateEmail){
    auto params=GetParam();
    EXPECT_EQ(IsValidEmail(params.email),params.is_valid);
}

INSTANTIATE_TEST_SUITE_P(EmailValidator,EmailValidatorTest,Values(
    EmailParams{"ujjwalvarma6948@gmail.com",true},
    EmailParams{"invalidemail.com",false}
));

//Question5- Write a test using EXPECT_THAT with matchers: StartsWith, EndsWith, ContainsSubstring.

TEST(StringMatchersTest,BasicMatchers){
    string test_string("Hello, this is a test string. We are here to help!");
    EXPECT_THAT(test_string,StartsWith("Hello"));
    EXPECT_THAT(test_string,EndsWith("help!"));
    EXPECT_THAT(test_string,HasSubstr("is a test"));
}

//Question6 - Test a function returning a vector: verify contents using ElementsAre, UnorderedElementsAre, Contains.
TEST(VectorTest,VerifyContents){
    vector<int>v={3,1,4,1,5,9,2,6,5};
    EXPECT_THAT(v,ElementsAre(1,1,2,3,4,5,5,6,9));
    EXPECT_THAT(v,UnorderedElementsAre(9,6,5,5,4,3,2,1,1));
    EXPECT_THAT(v,Contains(4));
    
}


// Question7- Demonstrate the difference between EXPECT_EQ and ASSERT_EQ in a failing scenario.


TEST(ExpectVsAssert,DemostrateDifference){
    int a=1;
   EXPECT_EQ(a,2);
   EXPECT_EQ(a,3);
   EXPECT_EQ(a,1);
//    ASSERT_EQ(a,2);
   ASSERT_EQ(a,1);
}

// Question8- Test a function with setup and teardown using Test Fixtures.
class BankAccount{
    double balance;
    public:
    BankAccount(double initial_balance){
        this->balance=initial_balance;
    }
    void deposit(double amount){
        if(amount>=0){
            balance+=amount;
        }
    }
    int displayBalance()const{
        // cout<<"Current Balance: "<<balance<<endl;
        return balance;
    }
};
class BankAccountTest:public::testing::Test{
    protected:
    BankAccount* account;
    void SetUp() override {
        cout<<"SetUp is Called with the intial_balance as 100"<<endl;
        account = new BankAccount(100.0);
    }
    void TearDown() override {
        cout<<"Tear Down is Called "<<endl;
        delete account;
    }
};

TEST_F(BankAccountTest,DepositIncreasesBalance){
    account->deposit(50);
    // account->displayBalance();
    EXPECT_EQ(account->displayBalance(),150);
}

//Question9- Write a test that checks multiple conditions on a value using AllOf / AnyOf matchers.

TEST(MatchAllOfAnyOfTest,CheckMultipleConditions){
    int value=10;
    EXPECT_THAT(value,AllOf(Gt(5),Lt(15),Eq(10)));
    EXPECT_THAT(value,AnyOf(Lt(5),Eq(10),Gt(100)));
}


//Question10-  Create a mock class for an interface with methods Connect(), Query(), Disconnect().

class DatabaseInterface{
    public:
    virtual ~DatabaseInterface()=default;
    virtual bool Connect(const string&url)=0;
    virtual string Query(const string&query)=0;
    virtual void Disconnect()=0;
};


class AtmServer{
    DatabaseInterface *db;
    public:
    AtmServer(DatabaseInterface*database){
        this->db=database;
    }
    bool performTransaction(const string&url,const string&query){
        if(db->Connect(url)){
            string result=db->Query(query);
            cout<<"Query Result: "<<result<<endl;
            db->Disconnect();
            return true;
        }
        return false;
    }
};
class MockDatabase:public DatabaseInterface{
    public:
    MOCK_METHOD(bool,Connect,(const string&url),(override));
    MOCK_METHOD(string,Query,(const string&query),(override));
    MOCK_METHOD(void,Disconnect,(),(override));
};


TEST(MockDatabaseTest,TestDatabaseOperations){
    MockDatabase mock_db;
    EXPECT_CALL(mock_db,Connect(_)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(mock_db,Query("Select* From Users")).Times(1).WillOnce(Return("User1,User2"));
    EXPECT_CALL(mock_db,Disconnect()).Times(1);
}

//Question11 - Mock a method that return a value and set expectations on return values using WillOnce and Wil Repeatedly.

class MyInterface{
    public:
    virtual ~MyInterface()=default;
    virtual int GetValue()=0;
};

class MockMyInterface:public MyInterface{
    public:
    MOCK_METHOD(int,GetValue,(),(override));
};

TEST(MockMyInterfaceTest,TestGetValue){
    MockMyInterface mock_obj;
    EXPECT_CALL(mock_obj,GetValue()).WillOnce(Return(42)).WillOnce(Return(100)).WillRepeatedly(Return(100));
    EXPECT_EQ(mock_obj.GetValue(),42);
    EXPECT_EQ(mock_obj.GetValue(),100);
    EXPECT_EQ(mock_obj.GetValue(),100);
}

//Question12-  Mock a void method that modifies a variable using Invoke or DoAll.

class Logger{
    public:
    virtual ~Logger()=default;
    virtual void Log(const string&message)=0;
};

class MockLogger:public Logger{
    public:
    MOCK_METHOD(void,Log,(const string&message),(override));
};

TEST(MockLoggerTest,TestLogModification){
    MockLogger mock_logger;
   int counter=0;
    EXPECT_CALL(mock_logger, Log(::testing::_))
        .WillOnce(::testing::Invoke([&counter](const std::string& msg) {
            counter++;  // side effect
        }));
         // Call the method
    mock_logger.Log("Hello World");

    // Verify the side effect
    EXPECT_EQ(counter, 1);

}

TEST(MockLoggerTeset,DoAllExample){
    MockLogger mock_logger;
    string log_message;
    int counter=0;
    EXPECT_CALL(mock_logger,Log(_)).WillOnce(::testing::DoAll(
        Invoke([&log_message](const string &msg){
            log_message=msg;
        }),
         ::testing::Invoke([&counter](const std::string& msg) { counter++; })
    ));
    mock_logger.Log("Test Message");
    EXPECT_EQ(log_message,"Test Message");
    EXPECT_EQ(counter,1);
}

//Question13- Mock a method with reference/pointer arguments and verify modifications to those arguments.

// class Processor{
//     public:
//     virtual ~Processor()=default;
//     virtual void Process(int &data)=0;
// };
// class MockProcessor:public Processor{
//     public:
//     MOCK_METHOD(void,Process,(int &data),(override));
// };

// TEST(MockProcessorTest,TestProcessModification){
//     MockProcessor mock_processor;
//     int value=10;
//     EXPECT_CALL(mock_processor,Process(::testing::ByRef(value))).WillOnce(Invoke([](int &data){
//         data+=5;
//     }));
//     mock_processor.Process(alue);
//     EXPECT_EQ(value,15);
// };


class Processor {
public:
    virtual void Process(int* value) = 0;
};

class MockProcessor : public Processor {
public:
    MOCK_METHOD(void, Process, (int* value), (override));
};

TEST(MockTest, PointerArgument) {
    MockProcessor mock;
    int x = 42;

    // Expect Process to be called with a pointer pointing to 42
    EXPECT_CALL(mock, Process(::testing::Pointee(42)))
        .WillOnce(::testing::Invoke([](int* val){ *val += 10; }));

    mock.Process(&x);

    // Verify side effect
    EXPECT_EQ(x, 52);
}

//Question14- Mock a method that shows the use of the AllOf and AnyOf matchers in argument expectation;
class Calculator{
    public:
    virtual ~Calculator()=default;
    virtual int add(int a,int b)=0;
};
class MockCalculator:public Calculator{
    public:
    MOCK_METHOD(int,add,(int a,int b),(override));
};
TEST(MockCalculatorTest,TestAdd){
    MockCalculator mock_calculator;
    EXPECT_CALL(mock_calculator,add(AllOf(Gt(0),Lt(100)),AllOf(Gt(0),Lt(100)))).WillOnce(Return(42));
    EXPECT_CALL(mock_calculator,add(AnyOf(Lt(0),Gt(100)),_)).WillOnce(Return(100));
    EXPECT_EQ(mock_calculator.add(10,20),42);
    EXPECT_EQ(mock_calculator.add(-5,10),100);
}


//Question15- Mock a sequence of method calls and verify the order of those calls using InSequence.
class Database{
    public:
    virtual ~Database()=default;
    virtual bool Connect(const string&url)=0;
    virtual string Query(const string&query)=0;
    virtual void Disconnect()=0;
};

class MockDatabase2:public Database{
    public:
           MOCK_METHOD(bool,Connect,(const string&url),(override));
    MOCK_METHOD(string,Query,(const string&query),(override));
    MOCK_METHOD(void,Disconnect,(),(override));
};
TEST(MockDatabase2Test,TestSequence){
    MockDatabase2 mock_db;
    {
        InSequence seq;
        EXPECT_CALL(mock_db,Connect(_)).Times(1).WillOnce(Return(true));
        EXPECT_CALL(mock_db,Query("Select* From Users")).Times(1).WillOnce(Return("User1,User2"));
        EXPECT_CALL(mock_db,Disconnect()).Times(1);
    }
    mock_db.Connect("localhost");
    mock_db.Query("Select* From Users");
    mock_db.Disconnect();
}


//Question16- Mock a class with multiple methods and demonstrate the use of NiceMock and StrictMock.
// Interface
// class Service {
// public:
//     virtual ~Service() = default;
//     virtual int Step1(int x) = 0;
//     virtual void Step2(const std::string& msg) = 0;
//     virtual int Step3() = 0;
// };

//Mock
// class MockService : public Service {
// public:
//     MOCK_METHOD(int, Step1, (int x), (override));
//     MOCK_METHOD(void, Step2, (const std::string& msg), (override));
//     MOCK_METHOD(int, Step3, (), (override));
// };

// Custom function for Invoke
// int CustomLogic(int x) {
//     return x * 2;
// }
// TEST(MockServiceTest,TestInvoke){
//     StrictMock<MockService>mock_service;
//     // NiceMock<MockService>mock_service;
//     {
//         InSequence seq;
//         EXPECT_CALL(mock_service,Step1(_)).WillOnce(Return(10));//Normal Return Functin;
//         //Second Logic DoAll -> print+invoke custom logic;
//         EXPECT_CALL(mock_service,Step1(20)).WillOnce(DoAll(
//             Invoke([](int x){cout<<"Logging From Do All: x="<<x<<endl;
//             return 0;}),
//             Invoke(CustomLogic)
//         ));

//          EXPECT_CALL(mock_service, Step2("hello"))
//             .WillOnce(DoAll(
//                 Invoke([](const std::string& msg) {
//                     std::cout << "Captured message: " << msg << std::endl;
//                 })
//             ));
//              EXPECT_CALL(mock_service, Step3())
//             .WillOnce(Return(999));
//     }
//       // Exercise calls in correct sequence
//     EXPECT_EQ(mock_service.Step1(10), 10);      // Return
//     EXPECT_EQ(mock_service.Step1(20), 40);       // DoAll + Invoke(CustomLogic)
//     mock_service.Step2("hello");                 // DoAll for logging
//     EXPECT_EQ(mock_service.Step3(), 999);

//     mock_service.Step1(20);
// }


//Question17- Mock a method that returns a reference and on the caller side modify the referenced value.
class DataStore{
    public:
    virtual ~DataStore()=default;
    virtual int& GetValue()=0; //return a reference;
};


class MockDataStore:public DataStore{
    public:
    MOCK_METHOD(int&, GetValue, (), (override));
};

TEST(MockDataStoreTest,TestGetValueReference){
    MockDataStore mock_obj;
    int value=42;
    EXPECT_CALL(mock_obj,GetValue()).WillOnce(ReturnRef(value));
    int &ref=mock_obj.GetValue();
    EXPECT_EQ(ref,42);
    ref=100;
    cout<<value<<endl;
}

//Question18- Mock a method that takes a lambda or std::function as an argument and invoke it within the mock method.
// class Processor{
//     public:
//     virtual ~Processor()=default;
//     virtual void AddElement(int value)=0;
// };
// class MockProcessor:public Processor{
//     public:
//     MOCK_METHOD(void,AddElement,(int value),(override));
// };

// TEST(MockProcessorTest,TestAddElement){
//     MockProcessor mock_processor;
//     vector<int>container;
//     ON_CALL(mock_processor, AddElement(_))
//         .WillByDefault(Invoke([&](int value) {
//             container.push_back(value);
//         }));

//     // Use the mock
//     mock_processor.AddElement(10);
//     mock_processor.AddElement(20);

//     // Verify the side effect
//     EXPECT_EQ(container.size(), 2);
//     EXPECT_EQ(container[0], 10);
//     EXPECT_EQ(container[1], 20);

// }


//Question19- Mock a method that uses the multiple dependency and verify interactions with all dependencies;
//This is the interface for the Database;
class DatabaseSqllite{
    public:
    virtual ~DatabaseSqllite()=default;
    virtual bool Connect()=0;
    virtual void Save(const string&data)=0;
};

class LoggerLite{
    public:
    virtual ~LoggerLite()=default;
    virtual void Log(const string&message)=0;
};

class Service{
    DatabaseSqllite* db;
    LoggerLite* logger;
    public:
    Service(DatabaseSqllite* database,LoggerLite* log){
        this->db=database;
        this->logger=log;
    }

    bool ProcessData(const string&data){
        if(!db->Connect()){
            logger->Log("Database connection failed");
            return false;
        }
        db->Save(data);
        logger->Log("Data saved successfully");
        return true;
    }
};

class MockDatabaseSqllite:public DatabaseSqllite{
    public:
    MOCK_METHOD(bool,Connect,(),(override));
    MOCK_METHOD(void,Save,(const string&data),(override));;
};

class MockLogger:public LoggerLite{
    public:
    MOCK_METHOD(void,Log,(const string&message),(override));
};

TEST(ServiceTest,TestProcessData){
    MockDatabaseSqllite mock_db;
    MockLogger mock_logger;
    Service service(&mock_db,&mock_logger);
    {
        InSequence seq;
        EXPECT_CALL(mock_db,Connect()).WillOnce(Return(true));
        EXPECT_CALL(mock_db,Save("Test Data")).Times(1);
        EXPECT_CALL(mock_logger,Log("Data saved successfully")).Times(1);
    }
    bool result=service.ProcessData("Test Data");
    EXPECT_TRUE(result);
}



//Question20- Write a complex workflow test: database Connect -> Debit -> Credit -> Disconnect with proper call order and return values.

// class Database{
//     public:
//     virtual ~Database()=default;
//     virtual bool Connect()=0;
//     virtual int Debit(int amount)=0;
//     virtual int Credit(int amount)=0;
//     virtual bool Disconnect()=0;
// };

// class MockDatabase:public Database{
//     public:
//     MOCK_METHOD(bool,Connect,(),(override));
//     MOCK_METHOD(int,Debit,(int amount),(override));
//     MOCK_METHOD(int,Credit,(int amount),(override));
//     MOCK_METHOD(bool,Disconnect,(),(override));
// };

// TEST(WorkFlowTest,DatabaseOperations){
//     MockDatabase mockDb;
//     {
//         InSequence seq;
//         EXPECT_CALL(mockDb,Connect).WillOnce(Return(true));
//         EXPECT_CALL(mockDb,Debit(100)).Times(1).WillOnce(Return(100));
//         EXPECT_CALL(mockDb,Credit(50)).Times(1).WillOnce(Return(150));
//         EXPECT_CALL(mockDb,Disconnect).Times(1).WillOnce(Return(false));
//     }

//     EXPECT_TRUE(mockDb.Connect());
//     EXPECT_EQ(mockDb.Debit(100),100);
//     EXPECT_EQ(mockDb.Credit(50),150);
//     EXPECT_FALSE(mockDb.Disconnect());
// }


//Question21- Test exception propagation from a mock method using EXPECT_THROW and Invoke.

class Database{
    public:
    virtual ~Database()=default;
    virtual void SaveData(const string&data)=0;
};

class Service{
    public:
    Database* db;
    public:
       Service(Database* db) : db(db) {}

    void Process(const std::string& data) {
        // Let’s say we just forward to DB,
        // and exceptions should propagate upward
        db->SaveData(data);
    }
};

// ---------------- Mock ----------------
class MockDatabase : public Database {
public:
    MOCK_METHOD(void, SaveData, (const std::string& data), (override));
};

TEST(ExceptionPropagationTest,SaveDataThrows){
     MockDatabase mockDb;
     Service service(&mockDb);
     EXPECT_CALL(mockDb,SaveData("invalid_data")).WillOnce(Throw(std::runtime_error("DB error")));
     EXPECT_THROW(service.Process("invalid_data"),std::runtime_error);
}


