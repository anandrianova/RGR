#include <iostream>
#include <string>
#include <vector>
#include <cstdint>
#include <stdexcept>      
#include <limits>         
#include <chrono>         
#include <thread>    
#include <unistd.h>
#include <termios.h>
#include <stdio.h>     
#include "caesar_binary.h"
#include "playfair_binary.h"
#include "caesar.h"
#include "playfair.h"
#include "codeword.h"
#include "file_processor.h"
#include "image_processor.h"
#include "key_generator.h"

using namespace std;

struct Algorithm {
    string name;
    string (*encrypt)(const string&, const string&);
    string (*decrypt)(const string&, const string&);
    vector<uint8_t> (*binaryEncrypt)(const vector<uint8_t>&, const string&);
    vector<uint8_t> (*binaryDecrypt)(const vector<uint8_t>&, const string&);
    string (*generateKey)();
};

string getPassword() {
    termios oldt;
    tcgetattr(STDIN_FILENO, &oldt);
    termios newt = oldt;
    newt.c_lflag &= ~ECHO; // Отключаем отображение вводимых символов
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    string pass;
    char c;
    
    while ((c = getchar()) != '\n') {
        if (c == 127 || c == 8) { // Обработка backspace (127 для Linux, 8 для некоторых систем)
            if (!pass.empty()) {
                pass.pop_back();
                cout << "\b \b"; // Стираем звездочку с экрана
                cout.flush();
            }
        } else {
            pass += c;
            cout << '*'; // Показываем звездочку вместо символа
            cout.flush();
        }
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt); // Возвращаем старые настройки терминала
    cout << endl; // Переходим на новую строку
    return pass;
}
void displayMenu() {
    cout << "\n=== Программа шифрования ===\n";
    cout << "1. Зашифровать текст\n";
    cout << "2. Расшифровать текст\n";
    cout << "3. Зашифровать текстовый файл\n";
    cout << "4. Расшифровать текстовый файл\n";
    cout << "5. Зашифровать изображение\n";
    cout << "6. Расшифровать изображение\n";
    cout << "7. Сгенерировать ключ\n";
    cout << "8. Выход\n";
}

void displayAlgorithms(const vector<Algorithm>& algorithms) {
    cout << "\nДоступные алгоритмы:\n";
    for (size_t i = 0; i < algorithms.size(); ++i) {
        cout << i + 1 << ". " << algorithms[i].name << "\n";
    }
}

int main() {
    setlocale(LC_ALL, "ru_RU.UTF-8");
    locale::global(locale("ru_RU.UTF-8"));
    wcout.imbue(locale());
    wcin.imbue(locale());

    string key = "123"; // Пароль по умолчанию 
    int count = 0, time = 0;
    string password;
    do {
        cout << "Введите пароль: ";
        cout.flush();
        password = getPassword(); // Используем функцию скрытого ввода

        if (password != key) {
            count++;
            cout << "Неверный пароль" << endl;
            if (count % 3 == 0) {
                time += 5;
                cout << "Вы ввели неправильный пароль уже " << count << " раз! Ждите " << time << " секунд для новой попытки." << endl;
                for (int i = 0; i < time; ++i) {
                    int dots = (i % 3) + 1;
                    cout << "\rОжидание: ";
                    for (int j = 0; j < dots; ++j) cout << ".";
                    cout << flush;
                    this_thread::sleep_for(chrono::seconds(1));
                }
                cout << endl;
            }
        }
    } while (password != key);
    cout << "Введен верный пароль.\nДобро пожаловать!" << endl;

    vector<Algorithm> algorithms = {
        {getCaesarName(), caesarEncrypt, caesarDecrypt, 
         caesarBinaryEncrypt, caesarBinaryDecrypt, generateCaesarKey},
        {getPlayfairName(), playfairEncrypt, playfairDecrypt,
         playfairBinaryEncrypt, playfairBinaryDecrypt, generatePlayfairKey},
        {getCodewordName(), codewordEncrypt, codewordDecrypt,
         codewordBinaryEncrypt, codewordBinaryDecrypt, generateCodewordKey}
    };

    while (true) {
        displayMenu();
        cout << "\nВыберите действие: ";
        
        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Неверный ввод. Пожалуйста, введите число.\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Очистка буфера

        if (choice == 8) break;

        if (choice < 1 || choice > 8) {
            cout << "Неверный выбор. Попробуйте снова.\n";
            continue;
        }
        
        try {
            displayAlgorithms(algorithms);
            cout << "Выберите алгоритм (1-" << algorithms.size() << "): ";
            
            int algoChoice;
            cin >> algoChoice;
            cin.ignore();

            if (algoChoice < 1 || algoChoice > static_cast<int>(algorithms.size())) {
                cout << "Неверный выбор алгоритма.\n";
                continue;
            }

            const Algorithm& algorithm = algorithms[algoChoice - 1];

            switch (choice) {
                case 1: {
                    string text, key;
                    cout << "Введите текст для шифрования: ";
                    getline(cin, text);
                    if (text.empty()) throw runtime_error("Текст не может быть пустым");
                    
                    cout << "Введите ключ: ";
                    getline(cin, key);
                    if (key.empty()) throw runtime_error("Ключ не может быть пустым");
                    
                    string encrypted = algorithm.encrypt(text, key);
                    cout << "Зашифрованный текст: " << encrypted << "\n";
                    break;
                }
                case 2: {
                    string text, key;
                    cout << "Введите текст для расшифрования: ";
                    getline(cin, text);
                    if (text.empty()) throw runtime_error("Текст не может быть пустым");
                    
                    cout << "Введите ключ: ";
                    getline(cin, key);
                    if (key.empty()) throw runtime_error("Ключ не может быть пустым");
                    
                    string decrypted = algorithm.decrypt(text, key);
                    cout << "Расшифрованный текст: " << decrypted << "\n";
                    break;
                }
                case 3: {
                    string inputPath, outputPath, key;
                    cout << "Введите путь к входному файлу: ";
                    getline(cin, inputPath);
                    cout << "Введите путь к выходному файлу: ";
                    getline(cin, outputPath);
                    cout << "Введите ключ: ";
                    getline(cin, key);
                    
                    processTextFile(inputPath, outputPath, algorithm.encrypt, key, true);
                    cout << "Текстовый файл успешно зашифрован.\n";
                    break;
                }
                case 4: {
                    string inputPath, outputPath, key;
                    cout << "Введите путь к входному файлу: ";
                    getline(cin, inputPath);
                    cout << "Введите путь к выходному файлу: ";
                    getline(cin, outputPath);
                    cout << "Введите ключ: ";
                    getline(cin, key);
                    
                    processTextFile(inputPath, outputPath, algorithm.decrypt, key, false);
                    cout << "Текстовый файл успешно расшифрован.\n";
                    break;
                }
                case 5: {
                    if (algoChoice == 1 || algoChoice == 2) {
                        cout << "Этот алгоритм не рекомендуется для изображений. Продолжить? (y/n): ";
                        char answer;
                        cin >> answer;
                        cin.ignore();
                        if (answer != 'y' && answer != 'Y') continue;
                    }
                    
                    string inputPath, outputPath, key;
                    cout << "Введите путь к входному изображению: ";
                    getline(cin, inputPath);
                    cout << "Введите путь к выходному изображению: ";
                    getline(cin, outputPath);
                    cout << "Введите ключ: ";
                    getline(cin, key);
                    
                    processImageFile(inputPath, outputPath, algorithm.binaryEncrypt, key, true);
                    cout << "Изображение успешно зашифровано.\n";
                    break;
                }
                case 6: {
                    if (algoChoice == 1 || algoChoice == 2) {
                        cout << "Этот алгоритм не рекомендуется для изображений. Продолжить? (y/n): ";
                        char answer;
                        cin >> answer;
                        cin.ignore();
                        if (answer != 'y' && answer != 'Y') continue;
                    }
                    
                    string inputPath, outputPath, key;
                    cout << "Введите путь к входному изображению: ";
                    getline(cin, inputPath);
                    cout << "Введите путь к выходному изображению: ";
                    getline(cin, outputPath);
                    cout << "Введите ключ: ";
                    getline(cin, key);
                    
                    processImageFile(inputPath, outputPath, algorithm.binaryDecrypt, key, false);
                    cout << "Изображение успешно расшифровано.\n";
                    break;
                }
                case 7: {
                    string key = algorithm.generateKey();
                    cout << "Сгенерированный ключ: " << key << "\n";
                    break;
                }
            }
        } catch (const invalid_argument& e) {
            cerr << "Ошибка ввода: " << e.what() << "\n";
        } catch (const runtime_error& e) {
            cerr << "Ошибка выполнения: " << e.what() << "\n";
        } catch (const exception& e) {
            cerr << "Неизвестная ошибка: " << e.what() << "\n";
        } catch (...) {
            cerr << "Критическая неизвестная ошибка\n";
        }
    }

    return 0;
}