#ifndef KEY_GENERATOR_H
#define KEY_GENERATOR_H

#include <string>

std::string generateKey(const std::string& (*keyGenFunc)());

#endif