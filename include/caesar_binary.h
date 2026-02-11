#ifndef CAESAR_BINARY_H
#define CAESAR_BINARY_H

#include <vector>
#include <string>
#include <cstdint>

std::vector<uint8_t> caesarBinaryEncrypt(const std::vector<uint8_t>& data, const std::string& key);
std::vector<uint8_t> caesarBinaryDecrypt(const std::vector<uint8_t>& data, const std::string& key);

#endif