cmake_minimum_required(VERSION 3.10)
project(EncryptionAlgorithmRGR)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra")

add_definitions(-D_UNICODE -DUNICODE)

include_directories(include)

# Основное приложение
set(SOURCES
    src/main.cpp
    src/caesar.cpp
    src/caesar_binary.cpp
    src/playfair.cpp
    src/playfair_binary.cpp
    src/codeword.cpp
    src/file_processor.cpp
    src/image_processor.cpp
    src/key_generator.cpp
)

add_executable(EncryptionAlgorithmRGR ${SOURCES})

# Настройки для Linux/WSL
if(UNIX)
    find_package(Threads REQUIRED)
    target_link_libraries(EncryptionAlgorithmRGR
        PRIVATE
        stdc++fs
        ${CMAKE_THREAD_LIBS_INIT}
    )
    
    # Создание динамических библиотек
    add_library(caesar SHARED src/caesar.cpp src/caesar_binary.cpp)
    add_library(playfair SHARED src/playfair.cpp src/playfair_binary.cpp)
    add_library(codeword SHARED src/codeword.cpp)
endif()

# Настройки для Windows
if(WIN32)
    # Создание DLL
    add_library(caesar SHARED src/caesar.cpp src/caesar_binary.cpp)
    add_library(playfair SHARED src/playfair.cpp src/playfair_binary.cpp)
    add_library(codeword SHARED src/codeword.cpp)
    
    target_link_libraries(EncryptionAlgorithmRGR)
endif()