#include "caesar.h"
#include <stdexcept>
#include <random>
#include <codecvt>
#include <locale>
#include <cwctype>
#include <algorithm>

using namespace std;

bool isRussianChar(wchar_t c) {
    return (c >= L'А' && c <= L'я') || c == L'ё' || c == L'Ё';
}

wstring caesarProcess(const wstring& text, int shift, bool encrypt) {
    wstring result;
    
    for (wchar_t c : text) {
        if (isRussianChar(c)) {
            wchar_t base = 0;
            if (c >= L'А' && c <= L'Я') base = L'А';
            else if (c >= L'а' && c <= L'я') base = L'а';
            else if (c == L'Ё') base = L'А';
            else if (c == L'ё') base = L'а';
            
            if (base != 0) {
                int offset = (c - base + (encrypt ? shift : -shift) + 32) % 32;
                if (offset < 0) offset += 32;
                c = base + offset;
            }
        }
        else if (iswalpha(c)) {
            wchar_t base = iswupper(c) ? L'A' : L'a';
            c = base + (c - base + (encrypt ? shift : -shift) + 26) % 26;
        }
        result += c;
    }
    
    return result;
}

string caesarEncrypt(const string& text, const string& key) {
    try {
        int shift = stoi(key);
        wstring_convert<codecvt_utf8<wchar_t>> converter;
        wstring wide = converter.from_bytes(text);
        wstring result = caesarProcess(wide, shift, true);
        return converter.to_bytes(result);
    } catch (...) {
        throw runtime_error("Неверный ключ шифра Цезаря");
    }
}

string caesarDecrypt(const string& text, const string& key) {
    try {
        int shift = stoi(key);
        wstring_convert<codecvt_utf8<wchar_t>> converter;
        wstring wide = converter.from_bytes(text);
        wstring result = caesarProcess(wide, shift, false);
        return converter.to_bytes(result);
    } catch (...) {
        throw runtime_error("Неверный ключ шифра Цезаря");
    }
}

string generateCaesarKey() {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dist(1, 31);
    return to_string(dist(gen));
}

const char* getCaesarName() {
    return "Шифр Цезаря";
}