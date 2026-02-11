#ifndef IMAGE_PROCESSOR_H
#define IMAGE_PROCESSOR_H

#include <vector>
#include <string>
#include <cstdint>

using BinaryEncryptFunc = std::vector<uint8_t> (*)(const std::vector<uint8_t>&, const std::string&);

void processImageFile(const std::string& inputPath,
                    const std::string& outputPath,
                    BinaryEncryptFunc encryptFunc,
                    const std::string& key,
                    bool isEncrypt);

#endif