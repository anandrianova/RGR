#include "playfair.h"
#include <algorithm>
#include <stdexcept>
#include <random>
#include <cwctype>
#include <unordered_set>
#include <locale>
#include <clocale>
#include <vector>
#include <codecvt>

using namespace std;

wstring utf8_to_wstring(const string& str) {
    wstring_convert<codecvt_utf8<wchar_t>> conv;
    return conv.from_bytes(str);
}

string wstring_to_utf8(const wstring& str) {
    wstring_convert<codecvt_utf8<wchar_t>> conv;
    return conv.to_bytes(str);
}

namespace {
    wstring prepareKey(const wstring& key) {
        wstring result;
        unordered_set<wchar_t> used;
        
        for (wchar_t c : key) {
            wchar_t upper = towupper(c);
            if (iswprint(upper) && used.find(upper) == used.end()) {
                result += upper;
                used.insert(upper);
            }
        }
        return result;
    }

    void generateSquare(const wstring& key, wchar_t square[5][5]) {
        wstring cleanKey = prepareKey(key);
        unordered_set<wchar_t> used;
        size_t pos = 0;
        
        for (wchar_t c : cleanKey) {
            if (pos >= 25) break;
            if (used.find(c) == used.end()) {
                square[pos/5][pos%5] = c;
                used.insert(c);
                pos++;
            }
        }
        
        for (wchar_t c = 32; pos < 25 && c < 0xFFFF; ++c) {
            if (iswprint(c) && used.find(c) == used.end()) {
                square[pos/5][pos%5] = c;
                pos++;
            }
        }
    }

    void findPosition(const wchar_t square[5][5], wchar_t c, int& row, int& col) {
        for (row = 0; row < 5; ++row) {
            for (col = 0; col < 5; ++col) {
                if (square[row][col] == c) {
                    return;
                }
            }
        }
        row = 0;
        col = 0;
    }

    wstring prepareText(const wstring& text) {
        wstring result;
        
        for (size_t i = 0; i < text.length(); ) {
            while (i < text.length() && text[i] == L' ') i++;
            if (i >= text.length()) break;
            
            wchar_t first = text[i++];
            
            wchar_t second = L' ';
            while (i < text.length() && text[i] == L' ') i++;
            if (i < text.length()) {
                second = text[i];
                if (second == first) second = L' ';
                else i++;
            }
            
            result += first;
            result += second;
        }
        return result;
    }

    wstring processPair(wchar_t a, wchar_t b, const wchar_t square[5][5], bool encrypt) {
        int a_row, a_col, b_row, b_col;
        findPosition(square, a, a_row, a_col);
        findPosition(square, b, b_row, b_col);
        
        if (a_row == b_row) {
            a_col = (a_col + (encrypt ? 1 : 4)) % 5;
            b_col = (b_col + (encrypt ? 1 : 4)) % 5;
        }
        else if (a_col == b_col) {
            a_row = (a_row + (encrypt ? 1 : 4)) % 5;
            b_row = (b_row + (encrypt ? 1 : 4)) % 5;
        }
        else {
            swap(a_col, b_col);
        }
        
        return wstring(1, square[a_row][a_col]) + square[b_row][b_col];
    }
}

string playfairEncrypt(const string& text, const string& key) {
    if (text.empty()) return "";
    
    setlocale(LC_ALL, "");
    
    wstring wide_text = utf8_to_wstring(text);
    wstring wide_key = utf8_to_wstring(key);
    
    wchar_t square[5][5];
    generateSquare(wide_key, square);
    
    wstring prepared = prepareText(wide_text);
    wstring result;
    
    for (size_t i = 0; i < prepared.length(); i += 2) {
        if (i+1 >= prepared.length()) break;
        result += processPair(prepared[i], prepared[i+1], square, true);
    }
    
    return wstring_to_utf8(result);
}

string playfairDecrypt(const string& text, const string& key) {
    if (text.empty()) return "";
    
    setlocale(LC_ALL, "");
    
    wstring wide_text = utf8_to_wstring(text);
    wstring wide_key = utf8_to_wstring(key);
    
    wchar_t square[5][5];
    generateSquare(wide_key, square);
    
    wstring result;
    
    for (size_t i = 0; i < wide_text.length(); i += 2) {
        if (i+1 >= wide_text.length()) break;
        result += processPair(wide_text[i], wide_text[i+1], square, false);
    }
    
    return wstring_to_utf8(result);
}

string generatePlayfairKey() {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dist(33, 126);
    
    string key;
    const int key_length = 16;
    
    for (int i = 0; i < key_length; ++i) {
        char c = static_cast<char>(dist(gen));
        if (isprint(c) && c != ' ' && c != '\'' && c != '"' && c != '`') {
            key += c;
        } else {
            i--;
        }
    }
    
    return key;
}

const char* getPlayfairName() {
    return "Шифр Плейфора";
}