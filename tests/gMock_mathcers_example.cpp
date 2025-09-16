# include<gtest/gtest.h>
#include <vector>
#include <stdexcept>
#include "LibraryCode.hpp"
#include "ValidatorCode.hpp"
#include <iostream>
#include <gmock/gmock.h>
#include <optional>
#include <variant>
#include <list>

using namespace std;
using namespace testing;
//This is using plain test GMacro
TEST(MatchersTest,ExpectEq){
    EXPECT_EQ(1,1);
    EXPECT_EQ(2-2,0);
    EXPECT_TRUE(1==1);
}

//GMock Matchers Explicity Definied
TEST(MatchersTest,SimpleMatcher){
    testing::Matcher<int>is_one=1;
    testing::Matcher<int>is_zero=0;
    testing::Matcher<bool>is_true=true;

    EXPECT_TRUE(is_one.Matches(1));
    EXPECT_TRUE(is_zero.Matches(0));
    EXPECT_TRUE(is_true.Matches(true));
}

//GMOCK MATHCERS using EXPECT_THAT
TEST(MatchersTest,ExpectThat){
    EXPECT_THAT(1,1);
     EXPECT_THAT(2-2,0);
      EXPECT_THAT(1,1);
}

//EXPECT_THAT WITH MATCHERS

TEST(MatchersTest,SimpleMatcherExpectThat){
    testing::Matcher<int>is_one=1;
    testing::Matcher<int>is_zero=0;
    testing::Matcher<bool>is_true=true;

    EXPECT_THAT(1,is_one);
       EXPECT_TRUE(is_zero.Matches(0));
    EXPECT_TRUE(is_true.Matches(true));
}

TEST(MatchersTest,MatchersAreUsed){
  string test_string("Hello, this is a test string. We are here to help!");
  EXPECT_THAT(test_string,testing::StartsWith("Hello"));
  EXPECT_THAT(test_string,testing::MatchesRegex(".*is.*help.*"));
  int test_value=10;
  EXPECT_THAT(test_value,testing::AllOf(testing::Gt(5),testing::Lt(11)));
}

TEST(GenericComparison,SimpleComparison){
    int a=1;
    EXPECT_THAT(a,testing::Eq(1));
     EXPECT_THAT(a,testing::Ge(0));
      EXPECT_THAT(a,testing::Gt(0));
       EXPECT_THAT(a,testing::Lt(2));
        EXPECT_THAT(a,testing::Le(2));
         EXPECT_THAT(a,testing::Ne(2));
}

TEST(GenericComparison,BooleanComparison){
    int boolean_true=true;
    int boolean_false=false;
    EXPECT_THAT(boolean_true,testing::IsTrue());
    EXPECT_THAT(boolean_false,testing::IsFalse());
}
TEST(GenericComparison,PointerComparison){
    int *ptr_null=nullptr;
    int *ptr_valid=new int(1);
    EXPECT_THAT(ptr_null,testing::IsNull());
    EXPECT_THAT(ptr_valid,testing::NotNull());
}

TEST(ReferenceTest,SimpleTest){
    int a=1;
    int& a_ref=a;
    int b=1;
    EXPECT_THAT(a_ref,testing::Ref(a));
    EXPECT_THAT(b,testing::Not(testing::Ref(a)));
}

TEST(TypedEqTest,SimpleTest){
    char char_a='a';
    int int_a='a';
    EXPECT_THAT(char_a,testing::TypedEq<char>('a'));
    EXPECT_THAT(char_a,testing::Not(testing::TypedEq<char>('b')));
    EXPECT_THAT(int_a,testing::TypedEq<int>('a'));
}

TEST(VariantTest,SimpleTest){
    std::variant<int,float>var;
    var=1;
    EXPECT_THAT(var,1);
    EXPECT_THAT(var,testing::VariantWith<int>(1));
    EXPECT_THAT(std::get<int>(var),1);
    EXPECT_THAT(var,testing::Not(testing::VariantWith<float>(1)));

    var=1.1f;
    EXPECT_THAT(var,testing::VariantWith<float>(1.1f));
    EXPECT_THAT(std::get<float>(var),1.1);
    EXPECT_THAT(var,1.1f);
}

TEST(MatchersTest,StringEquivalence){
    auto str1=string("This is a test.");
    auto str2=string("THIS IS A TEST.");
    auto str3=string("Another Test");
    EXPECT_THAT(str1,testing::StrEq(str1));
    EXPECT_THAT(str1,testing::Eq(str1));
    EXPECT_THAT(str1,str1);


    EXPECT_THAT(str1,testing::StrNe(str2));
    EXPECT_THAT(str1,testing::Ne(str2));
    EXPECT_THAT(str1,testing::Not(testing::Eq(str2)));
    EXPECT_THAT(str1,testing::Not(str2));

    EXPECT_THAT(str1,testing::StrCaseEq(str2));
    EXPECT_THAT(str1,testing::StrCaseNe(str3));
}


TEST(MatchersTest,CompositeMatchersSimple){
    int a=1;
    EXPECT_THAT(a,testing::AllOf(testing::Gt(0),testing::Eq(1),testing::Lt(5)));
    //EXPECT_THAT(a,testing::Not(testing::AllOf(testing::Gt(0),testing::Eq(1),testing::Lt(5))));
    EXPECT_THAT(a,testing::AnyOf(testing::Eq(1),testing::Lt(0),testing::Gt(5)));
}

TEST(MatchersTest,CompositeMatchers){
    auto str=string("This is is aa test. Thanks for watching.");
    EXPECT_THAT(str,testing::AllOf(testing::HasSubstr("aa"),testing::HasSubstr("test")));
    EXPECT_THAT(str,testing::Not(testing::AllOf(testing::HasSubstr("aa"),testing::HasSubstr("bb"))));
    EXPECT_THAT(str,testing::AnyOf(testing::HasSubstr("aa"),testing::HasSubstr("bb")));


    vector<testing::Matcher<string>>matchers={testing::EndsWith("watching."),testing::HasSubstr("Thanks for")};
    EXPECT_THAT(str,testing::AllOfArray(matchers));

    bool selector=true;
    EXPECT_THAT(str,testing::Conditional(selector,testing::HasSubstr("aa"),testing::HasSubstr("bb")));
}

TEST(MatchersTest,Elementsare){
    vector<int>v={3,4,5,2,6,7,8,9,10};
    EXPECT_THAT(v,testing::ElementsAre(3,4,5,2,6,7,8,9,10));
}

TEST(MatchersTest,UnorderedElement){
    vector<int>v={3,4,5,2};
    EXPECT_THAT(v,testing::UnorderedElementsAre(4,3,5,2));
}

TEST(MatchersTest,WhenSorted){
    vector<int>v={3,4,5,2,6,7,8,9,10};
    EXPECT_THAT(v,testing::WhenSorted(testing::ElementsAre(2,3,4,5,6,7,8,9,10)));
    EXPECT_THAT(v,testing::WhenSortedBy(std::greater<int>(),testing::ElementsAre(10,9,8,7,6,5,4,3,2)));
}

TEST(MatchersTest,UnorderedElementsAreArray){
    vector<int>v={3,4,5,2,6,7,8,9,10};
    EXPECT_THAT(v,testing::UnorderedElementsAreArray({2,3,4,5,6,7,8,9,10}));
    EXPECT_THAT(v,testing::UnorderedElementsAreArray(v.begin(),v.end()));
}

TEST(MatchersTest,UnorderedElementsAreArraySet){
    vector<int>v={3,4,5,2,6,7,8,9,10};
    set<int>st(v.begin(),v.end());
    EXPECT_THAT(v,testing::UnorderedElementsAreArray(st.begin(),st.end()));
}

TEST(MatchersTest,ContainsMatchers){
    vector<int>v={4,6,8,2,2};
    vector<int>u={4,6};
    EXPECT_THAT(v,testing::Each(testing::Gt(1)));
    EXPECT_THAT(v,testing::Contains(6));
    EXPECT_THAT(u,testing::IsSubsetOf(v));

    EXPECT_THAT(v,testing::Contains(testing::Gt(6)));
    EXPECT_THAT(v,testing::Each(testing::AnyOf(testing::Gt(2),testing::Gt(0))));
}



 TEST(MatchersTest,ContainerMatchers_ContainsNtimes){
    vector<int>v={4,6,8,2,2,3,3,3,4};
    EXPECT_THAT(v,testing::Contains(3).Times(3));
    EXPECT_THAT(v,testing::Contains(4).Times(2));
    EXPECT_THAT(v,testing::Contains(1).Times(0));
 }

TEST(MatchersTest,ContainerMatchers_Pointwise){
    list<int>lhs{1,2,3};
    vector<int>rhs{4,5,6};
    EXPECT_THAT(lhs,testing::Pointwise(testing::Lt(),lhs));
    EXPECT_THAT(rhs,testing::Not(testing::Pointwise(testing::Gt(),rhs)));
}

TEST(MatchersTest,ContainerMatchers_ContinaerEq){
    vector<int>v1{1,2,3,4,5};
    vector<int>v2{1,2,3};
    EXPECT_THAT(v1,v2);
    EXPECT_THAT(v1,testing::ContainerEq(v2));
}

TEST(MatchersTest,MemberMatchers){
    map<int,int>m={{1,100},{2,200},{3,300}};
    EXPECT_THAT(m,testing::Each(testing::Pair(testing::Gt(0),testing::Gt(99))));
    EXPECT_THAT(m,testing::Each(testing::Key(testing::Gt(0))));
    EXPECT_THAT(m,testing::Each(testing::Pair(testing::_,testing::Gt(99))));
    EXPECT_THAT(m,testing::Each(testing::FieldsAre(testing::Gt(0),testing::AnyOf(testing::Gt(100),testing::Eq(100)))));
}

class MyClass1{
    public:
    int m_;
    MyClass1(int m){
        this->m_=m;
    }
};
TEST(MatchersTest,MemberMatchers_Field_Simple){
    MyClass1 obj(1);
    EXPECT_THAT(obj,testing::Field(&MyClass1::m_,testing::Ge(0)));
    EXPECT_THAT(obj.m_,testing::Ge(0));

}

TEST(PointerTest,Pointee_RawPointer_Simple){
    int *nptr=new int(10);
    EXPECT_THAT(*nptr,testing::Ge(9));
    EXPECT_THAT(nptr,testing::Pointee(testing::Ge(9)));
}

TEST(PointerTest,Pointee_SmartPointer_Container){
    vector<unique_ptr<int>>my_pointers;
    my_pointers.push_back(unique_ptr<int>(new int(1)));
    my_pointers.push_back(unique_ptr<int>(new int(2)));
    EXPECT_THAT(my_pointers,testing::Each(testing::Pointee(testing::Ge(2))));
    EXPECT_THAT(my_pointers,UnorderedElementsAre(testing::Pointee(2),testing::Pointee(1)));
}

TEST(PointerTest,Address){
    int n=10;
    int *n_ptr1=&n;
    int *n_ptr2=&n;
    EXPECT_THAT(n,Address(n_ptr1));
    EXPECT_THAT(n,Address(n_ptr2));
}

MATCHER(IsEven,""){
    return arg%2==0;
}
TEST(MatchersTest,CustomMatchers){
    EXPECT_THAT(9,IsEven());
    EXPECT_THAT(10,Not(IsEven()));
}

// MATCHER_P2(IsBetween,a,b
// string(negation ? "Isn't":"Is")+"between"+PrintToString(a)+"and"+PrintToString(b)){
//     return a<=arg and arg<=b;
// }

MATCHER_P(IsDivisibleBy,n, ""){
    *result_listener <<"where the remainder is "<<(arg%n);
    return (arg%n)==0;
}

TEST(CustomeMatchersTest,ExtraDescription){
    EXPECT_THAT(9,IsDivisibleBy(2));
    EXPECT_THAT(10,Not(IsDivisibleBy(2)));
}