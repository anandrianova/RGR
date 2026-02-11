#ifndef PLAYFAIR_BINARY_H
#define PLAYFAIR_BINARY_H

#include <vector>
#include <string>
#include <cstdint>

std::vector<uint8_t> playfairBinaryEncrypt(const std::vector<uint8_t>& data, const std::string& key);
std::vector<uint8_t> playfairBinaryDecrypt(const std::vector<uint8_t>& data, const std::string& key);

#endif