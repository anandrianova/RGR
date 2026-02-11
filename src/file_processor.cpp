#include "file_processor.h"
#include <fstream>
#include <stdexcept>
#include <filesystem>
#include <string>

using namespace std;
namespace fs = filesystem;

void processTextFile(const string& inputPath,
                   const string& outputPath,
                   EncryptFunc encryptFunc,
                   const string& key,
                   bool isEncrypt) {
    try {
        if (!fs::exists(inputPath)) {
            throw runtime_error("Файл не найден: " + inputPath);
        }
        
        fs::path outPath(outputPath);
        if (!outPath.parent_path().empty()) {
            fs::create_directories(outPath.parent_path());
        }
        
        ifstream input(inputPath, ios::binary);
        if (!input) throw runtime_error("Не удалось открыть входной файл: " + inputPath);
        
        ofstream output(outputPath, ios::binary);
        if (!output) throw runtime_error("Не удалось создать выходной файл: " + outputPath);
        
        string content((istreambuf_iterator<char>(input)),
                     istreambuf_iterator<char>());
        
        if (content.empty()) {
            throw runtime_error("Входной файл пуст: " + inputPath);
        }
        
        string processed = encryptFunc(content, key);
        output.write(processed.c_str(), processed.size());
        
    } catch (const fs::filesystem_error& e) {  // Исправлено
        throw runtime_error(string("Ошибка файловой системы: ") + e.what());
    } catch (const ios_base::failure& e) {
        throw runtime_error(string("Ошибка ввода-вывода: ") + e.what());
    }
}