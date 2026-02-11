#ifndef FILE_PROCESSOR_H
#define FILE_PROCESSOR_H

#include <string>

typedef std::string (*EncryptFunc)(const std::string&, const std::string&);

void processTextFile(const std::string& inputPath,
                   const std::string& outputPath,
                   EncryptFunc encryptFunc,
                   const std::string& key,
                   bool isEncrypt);

#endif