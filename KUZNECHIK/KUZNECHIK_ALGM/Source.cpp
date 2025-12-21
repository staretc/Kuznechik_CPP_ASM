// перед работой !!! настроить путь к файлу "50MB_file.txt"

#include <iostream>
#include <cmath>
#include <vector>
#include <fstream>
#include <cstdint>
#include <array>
#include <chrono>
#include <string>
#include <windows.h>
#include <random>
#include <fcntl.h>
#include <io.h> 
#include <thread>
#include <cstdint>
#include <iostream>
#include <iomanip>

const int BLOCK_SIZE = 16;

bool IsInited = false;

std::chrono::microseconds totalTime(0);

// HSV → RGB конвертер (hue от 0 до 1)
struct Color {
    int r, g, b;
};

const std::vector<std::wstring> girl = {
    L"⣿⡟⠙⠛⠋⠩⠭⣉⡛⢛⠫⠭⠄⠒⠄⠄⠄⠈⠉⠛⢿⣿⣿⣿⣿⣿⣿⣿⣿⣿",
    L"⣿⡇⠄⠄⠄⠄⣠⠖⠋⣀⡤⠄⠒⠄⠄⠄⠄⠄⠄⠄⠄⠄⣈⡭⠭⠄⠄⠄⠉⠙",
    L"⣿⡇⠄⠄⢀⣞⣡⠴⠚⠁⠄⠄⢀⠠⠄⠄⠄⠄⠄⠄⠄⠉⠄⠄⠄⠄⠄⠄⠄⠄",
    L"⣿⡇⠄⡴⠁⡜⣵⢗⢀⠄⢠⡔⠁⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄",
    L"⣿⡇⡜⠄⡜⠄⠄⠄⠉⣠⠋⠠⠄⢀⡄⠄⠄⣠⣆⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⢸",
    L"⣿⠸⠄⡼⠄⠄⠄⠄⢰⠁⠄⠄⠄⠈⣀⣠⣬⣭⣛⠄⠁⠄⡄⠄⠄⠄⠄⠄⢀⣿",
    L"⣏⠄⢀⠁⠄⠄⠄⠄⠇⢀⣠⣴⣶⣿⣿⣿⣿⣿⣿⡇⠄⠄⡇⠄⠄⠄⠄⢀⣾⣿",
    L"⣿⣸⠈⠄⠄⠰⠾⠴⢾⣻⣿⣿⣿⣿⣿⣿⣿⣿⣿⢁⣾⢀⠁⠄⠄⠄⢠⢸⣿⣿",
    L"⣿⣿⣆⠄⠆⠄⣦⣶⣦⣌⣿⣿⣿⣿⣷⣋⣀⣈⠙⠛⡛⠌⠄⠄⠄⠄⢸⢸⣿⣿",
    L"⣿⣿⣿⠄⠄⠄⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⠇⠈⠄⠄⠄⠄⠄⠈⢸⣿⣿",
    L"⣿⣿⣿⠄⠄⠄⠘⣿⣿⣿⡆⢀⣈⣉⢉⣿⣿⣯⣄⡄⠄⠄⠄⠄⠄⠄⠄⠈⣿⣿",
    L"⣿⣿⡟⡜⠄⠄⠄⠄⠙⠿⣿⣧⣽⣍⣾⣿⠿⠛⠁⠄⠄⠄⠄⠄⠄⠄⠄⠃⢿⣿",
    L"⣿⡿⠰⠄⠄⠄⠄⠄⠄⠄⠄⠈⠉⠩⠔⠒⠉⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠐⠘⣿",
    L"⣿⠃⠃⠄⠄⠄⠄⠄⠄⣀⢀⠄⠄⡀⡀⢀⣤⣴⣤⣤⣀⣀⠄⠄⠄⠄⠄⠄⠁⢹"
};

// ассемблерные функции
extern "C" {
    void encrypt(uint8_t block[BLOCK_SIZE],
        uint8_t r_keys[10][BLOCK_SIZE],
        uint8_t L_S_table_precalc[BLOCK_SIZE][BLOCK_SIZE * BLOCK_SIZE][BLOCK_SIZE],
        uint8_t result_block[BLOCK_SIZE]);
    void encryptCounter(uint8_t counter_block[BLOCK_SIZE],
        uint8_t block[BLOCK_SIZE],
        uint8_t r_keys[10][BLOCK_SIZE],
        uint8_t L_S_table_precalc[BLOCK_SIZE][BLOCK_SIZE * BLOCK_SIZE][BLOCK_SIZE],
        uint8_t result_block[BLOCK_SIZE]);
    void decrypt(uint8_t block[BLOCK_SIZE],
        uint8_t r_keys[10][BLOCK_SIZE],
        uint8_t L_table_precalc_inverse[BLOCK_SIZE][BLOCK_SIZE * BLOCK_SIZE][BLOCK_SIZE],
        uint8_t S_L_table_precalc[BLOCK_SIZE][BLOCK_SIZE * BLOCK_SIZE][BLOCK_SIZE],
        uint8_t Pi_table_inverse[BLOCK_SIZE * BLOCK_SIZE],
        uint8_t result_block[BLOCK_SIZE]);
}

// таблица нелинейного преобразования
uint8_t Pi_table[BLOCK_SIZE * BLOCK_SIZE] = {
    0xFC, 0xEE, 0xDD, 0x11, 0xCF, 0x6E, 0x31, 0x16, 0xFB, 0xC4, 0xFA, 0xDA, 0x23, 0xC5, 0x04, 0x4D,
    0xE9, 0x77, 0xF0, 0xDB, 0x93, 0x2E, 0x99, 0xBA, 0x17, 0x36, 0xF1, 0xBB, 0x14, 0xCD, 0x5F, 0xC1,
    0xF9, 0x18, 0x65, 0x5A, 0xE2, 0x5C, 0xEF, 0x21, 0x81, 0x1C, 0x3C, 0x42, 0x8B, 0x01, 0x8E, 0x4F,
    0x05, 0x84, 0x02, 0xAE, 0xE3, 0x6A, 0x8F, 0xA0, 0x06, 0x0B, 0xED, 0x98, 0x7F, 0xD4, 0xD3, 0x1F,
    0xEB, 0x34, 0x2C, 0x51, 0xEA, 0xC8, 0x48, 0xAB, 0xF2, 0x2A, 0x68, 0xA2, 0xFD, 0x3A, 0xCE, 0xCC,
    0xB5, 0x70, 0x0E, 0x56, 0x08, 0x0C, 0x76, 0x12, 0xBF, 0x72, 0x13, 0x47, 0x9C, 0xB7, 0x5D, 0x87,
    0x15, 0xA1, 0x96, 0x29, 0x10, 0x7B, 0x9A, 0xC7, 0xF3, 0x91, 0x78, 0x6F, 0x9D, 0x9E, 0xB2, 0xB1,
    0x32, 0x75, 0x19, 0x3D, 0xFF, 0x35, 0x8A, 0x7E, 0x6D, 0x54, 0xC6, 0x80, 0xC3, 0xBD, 0x0D, 0x57,
    0xDF, 0xF5, 0x24, 0xA9, 0x3E, 0xA8, 0x43, 0xC9, 0xD7, 0x79, 0xD6, 0xF6, 0x7C, 0x22, 0xB9, 0x03,
    0xE0, 0x0F, 0xEC, 0xDE, 0x7A, 0x94, 0xB0, 0xBC, 0xDC, 0xE8, 0x28, 0x50, 0x4E, 0x33, 0x0A, 0x4A,
    0xA7, 0x97, 0x60, 0x73, 0x1E, 0x00, 0x62, 0x44, 0x1A, 0xB8, 0x38, 0x82, 0x64, 0x9F, 0x26, 0x41,
    0xAD, 0x45, 0x46, 0x92, 0x27, 0x5E, 0x55, 0x2F, 0x8C, 0xA3, 0xA5, 0x7D, 0x69, 0xD5, 0x95, 0x3B,
    0x07, 0x58, 0xB3, 0x40, 0x86, 0xAC, 0x1D, 0xF7, 0x30, 0x37, 0x6B, 0xE4, 0x88, 0xD9, 0xE7, 0x89,
    0xE1, 0x1B, 0x83, 0x49, 0x4C, 0x3F, 0xF8, 0xFE, 0x8D, 0x53, 0xAA, 0x90, 0xCA, 0xD8, 0x85, 0x61,
    0x20, 0x71, 0x67, 0xA4, 0x2D, 0x2B, 0x09, 0x5B, 0xCB, 0x9B, 0x25, 0xD0, 0xBE, 0xE5, 0x6C, 0x52,
    0x59, 0xA6, 0x74, 0xD2, 0xE6, 0xF4, 0xB4, 0xC0, 0xD1, 0x66, 0xAF, 0xC2, 0x39, 0x4B, 0x63, 0xB6
};

uint8_t Pi_table_inverse[BLOCK_SIZE * BLOCK_SIZE] = {
    0xA5, 0x2D, 0x32, 0x8F, 0x0E, 0x30, 0x38, 0xC0, 0x54, 0xE6, 0x9E, 0x39, 0x55, 0x7E, 0x52, 0x91,
    0x64, 0x03, 0x57, 0x5A, 0x1C, 0x60, 0x07, 0x18, 0x21, 0x72, 0xA8, 0xD1, 0x29, 0xC6, 0xA4, 0x3F,
    0xE0, 0x27, 0x8D, 0x0C, 0x82, 0xEA, 0xAE, 0xB4, 0x9A, 0x63, 0x49, 0xE5, 0x42, 0xE4, 0x15, 0xB7,
    0xC8, 0x06, 0x70, 0x9D, 0x41, 0x75, 0x19, 0xC9, 0xAA, 0xFC, 0x4D, 0xBF, 0x2A, 0x73, 0x84, 0xD5,
    0xC3, 0xAF, 0x2B, 0x86, 0xA7, 0xB1, 0xB2, 0x5B, 0x46, 0xD3, 0x9F, 0xFD, 0xD4, 0x0F, 0x9C, 0x2F,
    0x9B, 0x43, 0xEF, 0xD9, 0x79, 0xB6, 0x53, 0x7F, 0xC1, 0xF0, 0x23, 0xE7, 0x25, 0x5E, 0xB5, 0x1E,
    0xA2, 0xDF, 0xA6, 0xFE, 0xAC, 0x22, 0xF9, 0xE2, 0x4A, 0xBC, 0x35, 0xCA, 0xEE, 0x78, 0x05, 0x6B,
    0x51, 0xE1, 0x59, 0xA3, 0xF2, 0x71, 0x56, 0x11, 0x6A, 0x89, 0x94, 0x65, 0x8C, 0xBB, 0x77, 0x3C,
    0x7B, 0x28, 0xAB, 0xD2, 0x31, 0xDE, 0xC4, 0x5F, 0xCC, 0xCF, 0x76, 0x2C, 0xB8, 0xD8, 0x2E, 0x36,
    0xDB, 0x69, 0xB3, 0x14, 0x95, 0xBE, 0x62, 0xA1, 0x3B, 0x16, 0x66, 0xE9, 0x5C, 0x6C, 0x6D, 0xAD,
    0x37, 0x61, 0x4B, 0xB9, 0xE3, 0xBA, 0xF1, 0xA0, 0x85, 0x83, 0xDA, 0x47, 0xC5, 0xB0, 0x33, 0xFA,
    0x96, 0x6F, 0x6E, 0xC2, 0xF6, 0x50, 0xFF, 0x5D, 0xA9, 0x8E, 0x17, 0x1B, 0x97, 0x7D, 0xEC, 0x58,
    0xF7, 0x1F, 0xFB, 0x7C, 0x09, 0x0D, 0x7A, 0x67, 0x45, 0x87, 0xDC, 0xE8, 0x4F, 0x1D, 0x4E, 0x04,
    0xEB, 0xF8, 0xF3, 0x3E, 0x3D, 0xBD, 0x8A, 0x88, 0xDD, 0xCD, 0x0B, 0x13, 0x98, 0x02, 0x93, 0x80,
    0x90, 0xD0, 0x24, 0x34, 0xCB, 0xED, 0xF4, 0xCE, 0x99, 0x10, 0x44, 0x40, 0x92, 0x3A, 0x01, 0x26,
    0x12, 0x1A, 0x48, 0x68, 0xF5, 0x81, 0x8B, 0xC7, 0xD6, 0x20, 0x0A, 0x08, 0x00, 0x4C, 0xD7, 0x74
};

// вектор линейного преобразования
uint8_t L_vector[BLOCK_SIZE] = {
    0x94, 0x20, 0x85, 0x10, 0xC2, 0xC0, 0x01, 0xFB, 0x01, 0xC0, 0xC2, 0x10, 0x85, 0x20, 0x94, 0x01
};

// таблица с предварительно вычисленными LS-преобразованиями
uint8_t L_S_table_precalc[BLOCK_SIZE][BLOCK_SIZE * BLOCK_SIZE][BLOCK_SIZE];

// таблица с предварительно вычисленными SL-преобразованиями для дешифрования
uint8_t S_L_table_precalc[BLOCK_SIZE][BLOCK_SIZE * BLOCK_SIZE][BLOCK_SIZE];

// таблица с предварительно вычисленными обратными L-преобразованиями
uint8_t L_table_precalc_inverse[BLOCK_SIZE][BLOCK_SIZE * BLOCK_SIZE][BLOCK_SIZE];

void test_GOST();

void test_50MB();

// Умножение в GF(2^8) с P(x)=x^8+x^7+x^6+x+1.
uint8_t GF2_multiply(uint8_t x, uint8_t y);

// R-блок
std::array<uint8_t, BLOCK_SIZE> R_func(std::array<uint8_t, BLOCK_SIZE> block);

// L-блок
std::array<uint8_t, BLOCK_SIZE> L_func(std::array<uint8_t, BLOCK_SIZE> block);

// инвертированниый R-блок
std::array<uint8_t, BLOCK_SIZE> R_inv(std::array<uint8_t, BLOCK_SIZE> block);

// инвертированниый L-блок
std::array<uint8_t, BLOCK_SIZE> L_inv(std::array<uint8_t, BLOCK_SIZE> block);

// генерация 10 раундовых ключей по мастер-ключу
void StretchKey(uint8_t key[BLOCK_SIZE * 2], uint8_t(&r_keys)[10][BLOCK_SIZE]);

// Шифрование в режиме гаммирования
// Гаммой выступает вектор инициализации
std::vector<uint8_t> CTR_Encrypt(uint64_t IV, uint8_t key[BLOCK_SIZE * 2], std::vector<uint8_t> plaintext);

// Дешифрование в режиме гаммирования
// Гаммой выступает вектор инициализации
std::vector<uint8_t> CTR_Decrypt(uint64_t IV, uint8_t key[BLOCK_SIZE * 2], std::vector<uint8_t> ciphertext);

void Init();

std::vector<uint8_t> ReadFile();

void GetSpeed(int size);

void PrintBonus();

void enableVirtualTerminal();

void printRainbowText();

// шифрование одного блока
std::vector<uint8_t> Encrypt(uint8_t key[BLOCK_SIZE * 2], std::vector<uint8_t> plaintext);

// расшифрование одного блока
std::vector<uint8_t> Decrypt(uint8_t key[BLOCK_SIZE * 2], std::vector<uint8_t> plaintext);

// инверсия ключей для дешифрования
void GetDecryptRoundKeys(uint8_t r_keys[10][BLOCK_SIZE], uint8_t(&r_keys_inv)[10][BLOCK_SIZE]);

int main()
{
    setlocale(LC_ALL, "");

    //test_50MB();

    //test_GOST();
    
    system("pause");
    return 0;
}

void test_GOST() {
    uint8_t key[BLOCK_SIZE * 2] = { 0x88,0x99,0xaa,0xbb,0xcc,0xdd,0xee,0xff,0x00,0x11,0x22,0x33,0x44,0x55,0x66,0x77,
        0xfe,0xdc,0xba,0x98,0x76,0x54,0x32,0x10,0x01,0x23,0x45,0x67,0x89,0xab,0xcd,0xef };

    std::vector<uint8_t> plaintext = { 0x11,0x22,0x33,0x44,0x55,0x66,0x77,0x00,0xff,0xee,0xdd,0xcc,0xbb,0xaa,0x99,0x88 };

    // шифруем
    auto ciphertext = Encrypt(key, plaintext);
    auto dec_plaintext = Decrypt(key, ciphertext);

    // выводим зашифрованный текст и расшифрованный
    std::cout << "Plaintext: ";

    size_t size = sizeof(plaintext) / sizeof(plaintext[0]);
    std::cout << std::hex << std::setfill('0');
    for (int i = 0; i < size; ++i) {
        std::cout << std::setw(2) << static_cast<int>(plaintext[i]);
    }

    std::cout << std::endl << std::endl << "Ciphertext: ";

    std::cout << std::hex << std::setfill('0');
    for (int i = 0; i < size; ++i) {
        std::cout << std::setw(2) << static_cast<int>(ciphertext[i]);
    }
    std::cout << std::endl << std::endl << "Decrypted plaintext: ";

    std::cout << std::hex << std::setfill('0');
    for (int i = 0; i < size; ++i) {
        std::cout << std::setw(2) << static_cast<int>(plaintext[i]);
    }
    std::cout << std::endl << std::endl;
}

void test_50MB() {
    // данные из файла
    auto plaintext = ReadFile();

    uint8_t key[BLOCK_SIZE * 2] = { 0x88,0x99,0xaa,0xbb,0xcc,0xdd,0xee,0xff,0x00,0x11,0x22,0x33,0x44,0x55,0x66,0x77,
        0xfe,0xdc,0xba,0x98,0x76,0x54,0x32,0x10,0x01,0x23,0x45,0x67,0x89,0xab,0xcd,0xef };

    // шифруем
    auto ciphertext = CTR_Encrypt(0x1234567, key, plaintext);
    std::cout << "Зашифровано !" << std::endl;

    // выводим скорость
    GetSpeed(plaintext.size());

    // расшифровываем
    auto decrypted = CTR_Decrypt(0x1234567, key, ciphertext);
    std::cout << "Расшифровано !" << std::endl;

    // выводим скорость
    GetSpeed(plaintext.size());

    PrintBonus();
}

// Умножение в GF(2^8) с P(x)=x^8+x^7+x^6+x+1.
uint8_t GF2_multiply(uint8_t x, uint8_t y) {
    uint8_t res = 0;

    while (y != 0) {
        if ((y & 1) == 1) { // если текущий бит y = 1, то домножаем на x
            res ^= x;
        }
        // сдвигаем x и при необходимости нормируем по P(x)
        if ((x & 0x80) != 0) {
            x = (x << 1) ^ 0xC3;
        }
        else {
            x = (x << 1);
        }
        // сдвигаем y
        y >>= 1;
    }

    return res;
}

// R-блок
std::array<uint8_t, BLOCK_SIZE> R_func(std::array<uint8_t, BLOCK_SIZE> block) {
    uint8_t acc = block[15];

    for (int i = BLOCK_SIZE - 2; i >= 0; --i) {
        block[i + 1] = block[i];
        acc ^= GF2_multiply(block[i], L_vector[i]);
    }
    block[0] = acc;

    return block;
}

// L-блок
std::array<uint8_t, BLOCK_SIZE> L_func(std::array<uint8_t, BLOCK_SIZE> block) {
    for (int j = 0; j < BLOCK_SIZE; ++j) {
        block = R_func(block);
    }

    return block;
}

// инвертированниый R-блок
std::array<uint8_t, BLOCK_SIZE> R_inv(std::array<uint8_t, BLOCK_SIZE> block) {
    uint8_t acc = block[0];

    for (int i = 0; i < BLOCK_SIZE - 1; ++i) {
        block[i] = block[i + 1];
        acc ^= GF2_multiply(block[i], L_vector[i]);
    }
    block[15] = acc;

    return block;
}

// инвертированниый L-блок
std::array<uint8_t, BLOCK_SIZE> L_inv(std::array<uint8_t, BLOCK_SIZE> block) {
    for (int j = 0; j < BLOCK_SIZE; ++j) {
        block = R_inv(block);
    }

    return block;
}

// генерация 10 раундовых ключей по мастер-ключу
void StretchKey(uint8_t key[BLOCK_SIZE * 2], uint8_t (& r_keys)[10][BLOCK_SIZE]) {

    std::array<uint8_t, BLOCK_SIZE> C;
    std::array<uint8_t, BLOCK_SIZE> left;
    std::array<uint8_t, BLOCK_SIZE> right;
    std::array<uint8_t, BLOCK_SIZE> z;

    for (int i = 0; i < BLOCK_SIZE; ++i) {
        left[i] = key[i];
        right[i] = key[i + 16];
    }

    // записываем первую пару ключей
    for (int k = 0; k < BLOCK_SIZE; ++k) {
        r_keys[0][k] = left[k];
        r_keys[1][k] = right[k];
    }

    // сеть фейстеля для выработки раундовых ключей
    for (int i = 1; i <= BLOCK_SIZE * 2; ++i) {
        C.fill(0);
        C[BLOCK_SIZE - 1] = static_cast<uint8_t>(i);
        C = L_func(C);

        for (int k = 0; k < BLOCK_SIZE; ++k) {
            z[k] = Pi_table[left[k] ^ C[k]];
        }

        z = L_func(z);

        for (int k = 0; k < BLOCK_SIZE; ++k) {
            z[k] ^= right[k];
        }

        right = left;
        left = z;

        if (i % 8 == 0) { // сохраняем сгенерированную пару ключей каждые 8 раундов
            for (int k = 0; k < BLOCK_SIZE; ++k) {
                r_keys[(i >> 2)][k] = left[k];
                r_keys[(i >> 2) + 1][k] = right[k];
            }
        }
    }
}

// Шифрование в режиме гаммирования
// Гаммой выступает вектор инициализации
std::vector<uint8_t> CTR_Encrypt(uint64_t IV, uint8_t key[BLOCK_SIZE * 2], std::vector<uint8_t> plaintext) {
    std::vector<uint8_t> ciphertext;
    uint8_t counter_block[BLOCK_SIZE];
    uint8_t result_block[BLOCK_SIZE];
    uint8_t last_block[BLOCK_SIZE];
    uint8_t r_keys[10][BLOCK_SIZE];

    // инициализируем шифр
    if (!IsInited) { Init(); }

    auto start = std::chrono::high_resolution_clock::now();

    // синтезируем раундовые ключи
    StretchKey(key, r_keys);

    // считаем полные блоки и хвост
    int numOfFullBlocks = plaintext.size() / 16;
    int tailLen = plaintext.size() - numOfFullBlocks * 16;

    // считаем раундовую гамму
    for (int k = 0; k < BLOCK_SIZE / 2; ++k) {
        counter_block[k] = static_cast<uint8_t>(IV >> (56 - k * 8));
        counter_block[k + 8] = counter_block[k];
    }

    for (int k = 0; k < numOfFullBlocks; ++k) {

        uint8_t curr_block[BLOCK_SIZE];
        for (int i = 0; i < BLOCK_SIZE; ++i) {
            curr_block[i] = plaintext[k * BLOCK_SIZE + i];
        }

        // шифруем
        encryptCounter(counter_block, curr_block, r_keys, L_S_table_precalc, result_block);

        for (int i = 0; i < BLOCK_SIZE; ++i) {
            ciphertext.push_back(result_block[i]);
        }

        // считаем раундовую гамму
        ++IV;
        for (int k = 0; k < BLOCK_SIZE / 2; ++k) {
            counter_block[k] = static_cast<uint8_t>(IV >> (56 - k * 8));
            counter_block[k + 8] = counter_block[k];
        }
    }
    // шифруем хвост
    if (tailLen > 0) {
        encrypt(counter_block, r_keys, L_S_table_precalc, last_block);

        for (int k = 0; k < tailLen; ++k) {
            ciphertext.push_back(plaintext[plaintext.size() - tailLen + k] ^ last_block[k]);
        }
    }

    auto end = std::chrono::high_resolution_clock::now();

    totalTime = std::chrono::duration_cast<std::chrono::microseconds>(end - start);

    return ciphertext;
}

// Дешифрование в режиме гаммирования
// Гаммой выступает вектор инициализации
std::vector<uint8_t> CTR_Decrypt(uint64_t IV, uint8_t key[BLOCK_SIZE * 2], std::vector<uint8_t> ciphertext) {
    std::vector<uint8_t> plaintext;
    uint8_t counter_block[BLOCK_SIZE];
    uint8_t result_block[BLOCK_SIZE];
    uint8_t last_block[BLOCK_SIZE];
    uint8_t r_keys[10][BLOCK_SIZE];

    if (!IsInited) { Init(); }

    // синтезируем раундовые ключи
    StretchKey(key, r_keys);

    // считаем полные блоки и хвост
    int numOfFullBlocks = ciphertext.size() / 16;
    int tailLen = ciphertext.size() - numOfFullBlocks * 16;

    // считаем раундовую гамму
    for (int k = 0; k < BLOCK_SIZE / 2; ++k) {
        counter_block[k] = static_cast<uint8_t>(IV >> (56 - k * 8));
        counter_block[k + 8] = counter_block[k];
    }

    for (int k = 0; k < numOfFullBlocks; ++k) {
        uint8_t curr_block[BLOCK_SIZE];
        for (int i = 0; i < BLOCK_SIZE; ++i) {
            curr_block[i] = ciphertext[k * BLOCK_SIZE + i];
        }

        // шифруем
        encryptCounter(counter_block, curr_block, r_keys, L_S_table_precalc, result_block);

        for (int i = 0; i < BLOCK_SIZE; ++i) {
            plaintext.push_back(result_block[i]);
        }

        // считаем раундовую гамму
        ++IV;
        for (int k = 0; k < BLOCK_SIZE / 2; ++k) {
            counter_block[k] = static_cast<uint8_t>(IV >> (56 - k * 8));
            counter_block[k + 8] = counter_block[k];
        }
    }
    // шифруем хвост
    if (tailLen > 0) {
        uint8_t last_block[BLOCK_SIZE];
        encrypt(counter_block, r_keys, L_S_table_precalc, last_block);

        for (int k = 0; k < tailLen; ++k) {
            plaintext.push_back(ciphertext[ciphertext.size() - tailLen + k] ^ last_block[k]);
        }
    }

    return plaintext;
}

void Init() {
    if (IsInited) {
        return;
    }

    std::array<uint8_t, BLOCK_SIZE> x;

    for (int i = 0; i < BLOCK_SIZE; ++i) { // 16 байт
        for (int j = 0; j < BLOCK_SIZE * BLOCK_SIZE; ++j) { // 256 комбинаций байт

            // заполняем таблицу для шифрования
            x.fill(0);
            x[i] = Pi_table[j];
            x = L_func(x);

            for (int k = 0; k < BLOCK_SIZE; ++k) {
                L_S_table_precalc[i][j][k] = x[k];
            }

            // заполняем таблицу для дешифрования
            x.fill(0);
            x[i] = Pi_table_inverse[j];
            x = L_inv(x);

            for (int k = 0; k < BLOCK_SIZE; ++k) {
                S_L_table_precalc[i][j][k] = x[k];
            }
        }
    }

    IsInited = true;
}

std::vector<uint8_t> ReadFile() {
    std::ifstream file("C:\\Users\\89201\\source\\repos\\Kuznechik_CPP_ASM\\KUZNECHIK\\KUZNECHIK_ALGM\\50MB_file.txt", std::ios::binary);

    if (!file.is_open()) {
        std::cerr << "Не удалось открыть файл!" << std::endl;
    }

    // Перемещаем указатель в конец файла, чтобы узнать размер
    file.seekg(0, std::ios::end);
    std::streamsize fileSize = file.tellg();
    file.seekg(0, std::ios::beg);  // Возвращаемся в начало

    // Создаем вектор нужного размера
    std::vector<uint8_t> data(fileSize);

    // Читаем файл в вектор
    if (!file.read(reinterpret_cast<char*>(data.data()), fileSize)) {
        std::cerr << "Ошибка при чтении файла!" << std::endl;
    }

    std::cout << "Прочитано " << data.size() << " байт" << std::endl;

    file.close();

    return data;
}

void GetSpeed(int size) {
    std::chrono::duration<double> seconds = totalTime;

    auto time = seconds.count();

    int MB_Size = 1000000;

    double speed = static_cast<double>(size) / MB_Size / time;

    std::cout << "Скорость: " << speed << " МБ/с" << std::endl;
}

void PrintBonus() {
    printRainbowText();
}

void enableVirtualTerminal() {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD m = 0;
    GetConsoleMode(h, &m);
    SetConsoleMode(h, m | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
}

void setRGB(int r, int g, int b) {
    std::wcout << L"\x1b[38;2;" << r << L";" << g << L";" << b << L"m";
}

void getRainbowColor(float phase, int x, int y, int& r, int& g, int& b) {
    float hue = fmod(phase + (float)x * 0.02 + (float)y * 0.05, 1.0f) * 6.0f;
    int seg = (int)hue;
    float frac = hue - seg;

    switch (seg % 6) {
    case 0: r = 255; g = (int)(255 * frac); b = 0; break;
    case 1: r = (int)(255 * (1 - frac)); g = 255; b = 0; break;
    case 2: r = 0; g = 255; b = (int)(255 * frac); break;
    case 3: r = 0; g = (int)(255 * (1 - frac)); b = 255; break;
    case 4: r = (int)(255 * frac); g = 0; b = 255; break;
    default: r = 255; g = 0; b = (int)(255 * (1 - frac)); break;
    }
}

void printRainbowText() {
    _setmode(_fileno(stdout), _O_U16TEXT);
    enableVirtualTerminal();

    int height = girl.size();

    // Выводим картинку первый раз (без цвета)
    for (const auto& line : girl) {
        std::wcout << line << L"\n";
    }
    std::wcout.flush();

    std::wcout << L"\x1b[?25l"; // Скрываем курсор

    float t = 0;

    while (true) {
        // Перемещаем курсор вверх на количество строк картинки
        std::wcout << L"\x1b[" << height << L"A";

        // Перерисовываем картинку с цветами
        for (int y = 0; y < height; y++) {
            std::wcout << L"\x1b[0G"; // В начало строки

            for (int x = 0; x < girl[y].length(); x++) {
                // Вычисляем цвет для каждого символа
                int r, g, b;
                getRainbowColor(t, x, y, r, g, b);

                // Эффект моргания/искрения
                float sparkle = sin(x * 0.4 + y * 0.3 + t * 5.0) * 0.5 + 0.5;
                float pulse = sin(t * 2.0) * 0.3 + 0.7;

                r = (int)(r * (0.6 + sparkle * 0.4) * pulse);
                g = (int)(g * (0.6 + sparkle * 0.4) * pulse);
                b = (int)(b * (0.6 + sparkle * 0.4) * pulse);

                setRGB(r, g, b);
                std::wcout << girl[y][x];
            }

            std::wcout << L"\x1b[E"; // На следующую строку
        }

        std::wcout.flush();
        t += 0.08;
        Sleep(60);
    }

    std::wcout << L"\x1b[?25h"; // Показываем курсор
    std::wcout << L"\x1b[0m";    // Сброс цвета
}

// шифрование одного блока
std::vector<uint8_t> Encrypt(uint8_t key[BLOCK_SIZE * 2], std::vector<uint8_t> plaintext) {
    std::vector<uint8_t> ciphertext;
    uint8_t result_block[BLOCK_SIZE];
    uint8_t r_keys[10][BLOCK_SIZE];

    // инициализируем шифр
    if (!IsInited) { Init(); }

    // синтезируем раундовые ключи
    StretchKey(key, r_keys);
    
    uint8_t curr_block[BLOCK_SIZE];
    for (int i = 0; i < BLOCK_SIZE; ++i) {
        curr_block[i] = plaintext[i];
    }

    // шифруем
    encrypt(curr_block, r_keys, L_S_table_precalc, result_block);

    for (int i = 0; i < BLOCK_SIZE; ++i) {
        ciphertext.push_back(result_block[i]);
    }

    return ciphertext;
}

// расшифрование одного блока
std::vector<uint8_t> Decrypt(uint8_t key[BLOCK_SIZE * 2], std::vector<uint8_t> ciphertext) {
    std::vector<uint8_t> plaintext;
    uint8_t result_block[BLOCK_SIZE];
    uint8_t r_keys[10][BLOCK_SIZE];
    uint8_t r_keys_inv[10][BLOCK_SIZE];

    if (!IsInited) { Init(); }

    // синтезируем обратные раундовые ключи
    StretchKey(key, r_keys);
    GetDecryptRoundKeys(r_keys, r_keys_inv);

    uint8_t curr_block[BLOCK_SIZE];
    for (int i = 0; i < BLOCK_SIZE; ++i) {
        curr_block[i] = ciphertext[i];
    }

    // расшифровываем
    decrypt(curr_block, r_keys, L_table_precalc_inverse, S_L_table_precalc, Pi_table_inverse, result_block);

    for (int i = 0; i < BLOCK_SIZE; ++i) {
        plaintext.push_back(result_block[i]);
    }

    return plaintext;
}

// инверсия ключей для дешифрования
void GetDecryptRoundKeys(uint8_t r_keys[10][BLOCK_SIZE], uint8_t (& r_keys_inv)[10][BLOCK_SIZE]) {

    for (int k = 1; k < 10; ++k) {
        std::array<uint8_t, BLOCK_SIZE> curr_keys;
        std::array<uint8_t, BLOCK_SIZE> inverted_keys;

        for (int i = 0; i < BLOCK_SIZE; ++i) {
            curr_keys[i] = r_keys[k][i];
        }

        inverted_keys = L_inv(curr_keys);

        for (int i = 0; i < BLOCK_SIZE; ++i) {
            r_keys_inv[k][i] = inverted_keys[i];
        }
    }
    for (int i = 0; i < BLOCK_SIZE; ++i) {
        r_keys_inv[0][i] = r_keys[0][i];
    }
}