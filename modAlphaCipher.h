/**
 * @file modAlphaCipher.h
 * @author Артём
 * @version 1.0
 * @date 2026-12-11
 * @brief Модуль шифра Гронсфельда для русского алфавита.
 * @details Реализует шифрование и дешифрование методом Гронсфельда 
 *          с поддержкой русского алфавита (33 символа).
 */

#pragma once
#include <vector>
#include <string>
#include <map>
#include <stdexcept>

/**
 * @brief Исключение для ошибок шифрования.
 * @details Наследуется от std::invalid_argument.
 */
class cipher_error : public std::invalid_argument {
public:
    explicit cipher_error(const std::string& what_arg) : std::invalid_argument(what_arg) {}
    explicit cipher_error(const char* what_arg) : std::invalid_argument(what_arg) {}
};

/**
 * @brief Класс для шифрования и дешифрования методом Гронсфельда.
 */
class modAlphaCipher {
private:
    std::wstring numAlpha = L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ"; ///< Алфавит (33 символа)
    std::map<wchar_t, int> alphaNum; ///< Ассоциативный массив "номер по символу"
    std::vector<int> key; ///< Ключ в числовом виде

    std::vector<int> convert(const std::wstring& s); ///< Преобразование строки в вектор
    std::wstring convert(const std::vector<int>& v); ///< Преобразование вектора в строку

    std::wstring getValidKey(const std::wstring& s); ///< Валидация и нормализация ключа
    std::wstring getValidOpenText(const std::wstring& s); ///< Валидация открытого текста
    std::wstring getValidCipherText(const std::wstring& s); ///< Валидация зашифрованного текста

public:
    modAlphaCipher() = delete; ///< Конструктор без параметров запрещен
    
    /**
     * @brief Конструктор с установкой ключа.
     * @param skey Строка ключа шифрования.
     * @throw cipher_error Если ключ пустой или содержит недопустимые символы.
     */
    modAlphaCipher(const std::wstring& skey);
    
    /**
     * @brief Зашифровывание текста.
     * @param open_text Открытый текст (строчные буквы преобразуются, остальные символы удаляются).
     * @return Зашифрованная строка.
     * @throw cipher_error Если после очистки текст пуст.
     */
    std::wstring encrypt(const std::wstring& open_text);
    
    /**
     * @brief Расшифровывание текста.
     * @param cipher_text Зашифрованный текст (только заглавные русские буквы).
     * @return Расшифрованная строка.
     * @throw cipher_error Если текст пустой или содержит недопустимые символы.
     */
    std::wstring decrypt(const std::wstring& cipher_text);
};
