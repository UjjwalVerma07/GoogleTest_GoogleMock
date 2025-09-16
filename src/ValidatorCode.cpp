#include "ValidatorCode.hpp"
#include <stdexcept>
Validator::Validator(int low,int high){
    mlow=low;
    mhigh=high;
}
bool Validator::inRange(int valueToTest){
    return mlow <= valueToTest and valueToTest<=mhigh;
}