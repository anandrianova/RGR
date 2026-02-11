#ifndef CAESAR_H
#define CAESAR_H

#include <string>

std::string caesarEncrypt(const std::string& data, const std::string& key);
std::string caesarDecrypt(const std::string& data, const std::string& key);
std::string generateCaesarKey();
const char* getCaesarName();

#endif