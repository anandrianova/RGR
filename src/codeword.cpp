#include "codeword.h"
#include <vector>
#include <stdexcept>
#include <random>
#include <algorithm>
#include <cctype>

using namespace std;

string codewordEncrypt(const string& data, const string& key) {
    if (key.empty()) throw runtime_error("Пустой ключ");
    
    string result;
    result.reserve(data.size());
    
    for (size_t i = 0; i < data.size(); ++i) {
        result += data[i] ^ key[i % key.size()];
    }
    
    return result;
}

vector<uint8_t> codewordBinaryEncrypt(const vector<uint8_t>& data, const string& key) {
    if (key.empty()) throw runtime_error("Пустой ключ");
    
    vector<uint8_t> result;
    result.reserve(data.size());
    
    for (size_t i = 0; i < data.size(); ++i) {
        result.push_back(data[i] ^ static_cast<uint8_t>(key[i % key.size()]));
    }
    
    return result;
}

string codewordDecrypt(const string& data, const string& key) {
    return codewordEncrypt(data, key);
}

vector<uint8_t> codewordBinaryDecrypt(const vector<uint8_t>& data, const string& key) {
    return codewordBinaryEncrypt(data, key);
}

string generateCodewordKey() {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dist(33, 126);
    
    string key;
    const int length = 16;
    
    for (int i = 0; i < length; ++i) {
        char c = static_cast<char>(dist(gen));
        if (isprint(c)) {
            key += c;
        } else {
            i--;
        }
    }
    
    return key;
}

const char* getCodewordName() {
    return "Шифр с кодовым словом";
}