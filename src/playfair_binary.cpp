#include "playfair_binary.h"
#include <vector>
#include <unordered_set>
#include <algorithm>
#include <stdexcept>

using namespace std;

static void generateBinarySquare(const vector<uint8_t>& key, uint8_t square[16][16]) {
    unordered_set<uint8_t> used;
    size_t pos = 0;
    
    // Заполняем квадрат символами из ключа
    for (uint8_t byte : key) {
        if (pos >= 256) break;
        if (used.insert(byte).second) {
            square[pos/16][pos%16] = byte;
            pos++;
        }
    }
    
    // Заполняем оставшиеся ячейки
    for (uint16_t byte = 0; byte < 256 && pos < 256; ++byte) {
        if (used.find(static_cast<uint8_t>(byte)) == used.end()) {
            square[pos/16][pos%16] = static_cast<uint8_t>(byte);
            pos++;
        }
    }
}

vector<uint8_t> playfairBinaryEncrypt(const vector<uint8_t>& data, const string& key) {
    if (key.empty()) throw runtime_error("Ключ не может быть пустым");
    
    vector<uint8_t> keyBytes(key.begin(), key.end());
    uint8_t square[16][16];
    generateBinarySquare(keyBytes, square);
    
    vector<uint8_t> result;
    result.reserve(data.size());
    
    for (size_t i = 0; i < data.size(); ) {
        uint8_t first = data[i++];
        uint8_t second = (i < data.size()) ? data[i++] : 0x00;
        
        uint8_t row1 = first / 16;
        uint8_t col1 = first % 16;
        uint8_t row2 = second / 16;
        uint8_t col2 = second % 16;
        
        if (row1 == row2) {
            result.push_back(square[row1][(col1 + 1) % 16]);
            result.push_back(square[row2][(col2 + 1) % 16]);
        }
        else if (col1 == col2) {
            result.push_back(square[(row1 + 1) % 16][col1]);
            result.push_back(square[(row2 + 1) % 16][col2]);
        }
        else {
            result.push_back(square[row1][col2]);
            result.push_back(square[row2][col1]);
        }
    }
    
    return result;
}

vector<uint8_t> playfairBinaryDecrypt(const vector<uint8_t>& data, const string& key) {
    if (key.empty()) throw runtime_error("Ключ не может быть пустым");
    
    vector<uint8_t> keyBytes(key.begin(), key.end());
    uint8_t square[16][16];
    generateBinarySquare(keyBytes, square);
    
    vector<uint8_t> result;
    result.reserve(data.size());
    
    for (size_t i = 0; i < data.size(); ) {
        uint8_t first = data[i++];
        uint8_t second = (i < data.size()) ? data[i++] : 0x00;
        
        uint8_t row1 = first / 16;
        uint8_t col1 = first % 16;
        uint8_t row2 = second / 16;
        uint8_t col2 = second % 16;
        
        if (row1 == row2) {
            result.push_back(square[row1][(col1 + 15) % 16]);
            result.push_back(square[row2][(col2 + 15) % 16]);
        }
        else if (col1 == col2) {
            result.push_back(square[(row1 + 15) % 16][col1]);
            result.push_back(square[(row2 + 15) % 16][col2]);
        }
        else {
            result.push_back(square[row1][col2]);
            result.push_back(square[row2][col1]);
        }
    }
    
    return result;
}