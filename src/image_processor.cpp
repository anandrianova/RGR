#include "image_processor.h"
#include <fstream>
#include <stdexcept>
#include <filesystem>
#include <vector>
#include <cstdint>
#include <iterator>
#include <algorithm>
#include <string>  

using namespace std;
namespace fs = filesystem;

void processImageFile(const string& inputPath,
                    const string& outputPath,
                    BinaryEncryptFunc encryptFunc,
                    const string& key,
                    bool isEncrypt) {
    try {
        if (!fs::exists(inputPath)) {
            throw runtime_error("Входной файл не существует: " + inputPath);
        }

        ifstream input(inputPath, ios::binary);
        if (!input) {
            throw runtime_error("Не удалось открыть входной файл: " + inputPath);
        }

        fs::path outPath(outputPath);
        if (!outPath.parent_path().empty()) {
            fs::create_directories(outPath.parent_path());
        }

        ofstream output(outputPath, ios::binary);
        if (!output) {
            throw runtime_error("Не удалось создать выходной файл: " + outputPath);
        }

        vector<char> charData(
            (istreambuf_iterator<char>(input)),
            istreambuf_iterator<char>()
        );

        vector<uint8_t> data;
        data.reserve(charData.size());
        transform(
            charData.begin(),
            charData.end(),
            back_inserter(data),
            [](char c) { return static_cast<uint8_t>(c); }
        );

        vector<uint8_t> processed = encryptFunc(data, key);

        output.write(
            reinterpret_cast<const char*>(processed.data()),
            processed.size()
        );

    } catch (const fs::filesystem_error& e) {  // Исправлено
        throw runtime_error(string("Ошибка файловой системы: ") + e.what());
    } catch (const ios_base::failure& e) {
        throw runtime_error(string("Ошибка ввода-вывода: ") + e.what());
    } catch (const exception& e) {
        throw runtime_error(string("Ошибка обработки: ") + e.what());
    }
}