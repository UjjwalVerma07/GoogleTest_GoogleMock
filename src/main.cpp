#include <iostream>
using namespace std;
int multiply(int a, int b) {
    return a * b;
}
int countPositive(vector<int>&arr){
    int count=0;
    for(auto ele:arr){
        if(ele>=0){
         count++;
        }
    }
    return count;
}
double mySqrt(double input){
    if(input<0){
        throw runtime_error("Negative Argument!");
    }
    return sqrt(input);
}

void toUpper(char *inputString){
    for(int i=0;i<strlen(inputString);i++){
        inputString[i]=toupper(inputString[i]);
    }
}
int fibo(int n){
    if(n<=1){
        return n;
    }
    return fibo(n-1)+fibo(n-2);
}
int main() {
    cout << "2 * 3 = " << multiply(2, 3) << std::endl;
    return 0;
}
