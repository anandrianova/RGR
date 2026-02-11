#ifndef CODEWORD_H
#define CODEWORD_H

#include <string>
#include <vector>
#include <cstdint>

std::string codewordEncrypt(const std::string&, const std::string& key);
std::string codewordDecrypt(const std::string&, const std::string& key);
std::vector<uint8_t> codewordBinaryEncrypt(const std::vector<uint8_t>&, const std::string& key);
std::vector<uint8_t> codewordBinaryDecrypt(const std::vector<uint8_t>&, const std::string& key);
std::string generateCodewordKey();
const char* getCodewordName();

#endif