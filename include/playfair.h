#ifndef PLAYFAIR_H
#define PLAYFAIR_H

#include <string>

std::string playfairEncrypt(const std::string& text, const std::string& key);
std::string playfairDecrypt(const std::string& text, const std::string& key);
std::string generatePlayfairKey();
const char* getPlayfairName();

#endif