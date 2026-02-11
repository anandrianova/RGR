#include "key_generator.h"
#include <string>  
#include <stdexcept> 

using namespace std;

string generateKey(const string& (*keyGenFunc)()) {
    if (!keyGenFunc) {
        throw runtime_error("Неверная функция генерации ключа");
    }
    return keyGenFunc();
}