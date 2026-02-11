#include "caesar_binary.h"
#include <stdexcept>
#include <vector>

using namespace std;

vector<uint8_t> caesarBinaryEncrypt(const vector<uint8_t>& data, const string& key) {
    try {
        int shift = stoi(key) % 256;
        vector<uint8_t> result;
        result.reserve(data.size());
        
        for (uint8_t byte : data) {
            result.push_back((byte + shift) % 256);
        }
        return result;
    } catch (...) {
        throw runtime_error("Неверный ключ шифра Цезаря");
    }
}

vector<uint8_t> caesarBinaryDecrypt(const vector<uint8_t>& data, const string& key) {
    return caesarBinaryEncrypt(data, "-" + key);
}