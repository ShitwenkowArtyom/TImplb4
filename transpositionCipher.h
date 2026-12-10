/**
 * @file transpositionCipher.h
 * @author Артём
 * @version 1.0
 * @date 2026-12-11
 * @brief Модуль шифра табличной маршрутной перестановки.
 * @details Запись по горизонтали слева направо, считывание сверху вниз, справа налево.
 */

#pragma once
#include <string>
#include <stdexcept>

/**
 * @brief Исключение для ошибок шифрования.
 */
class cipher_error : public std::invalid_argument {
public:
    explicit cipher_error(const std::string& what_arg) : std::invalid_argument(what_arg) {}
    explicit cipher_error(const char* what_arg) : std::invalid_argument(what_arg) {}
};

/**
 * @brief Класс для шифрования методом табличной маршрутной перестановки.
 */
class TranspositionCipher {
private:
    int cols; ///< Количество столбцов таблицы (ключ)

    /**
     * @brief Валидация входного текста.
     * @param text Исходный текст.
     * @return Валидный текст.
     * @throw cipher_error Если текст пустой или содержит непечатные символы.
     */
    std::wstring getValidText(const std::wstring& text);

public:
    TranspositionCipher() = delete; ///< Конструктор без параметров запрещен
    
    /**
     * @brief Конструктор с установкой ключа.
     * @param key Количество столбцов (должно быть > 1).
     * @throw cipher_error Если ключ <= 1 или слишком велик.
     */
    TranspositionCipher(int key);
    
    /**
     * @brief Зашифровывание текста.
     * @param text Открытый текст.
     * @return Зашифрованная строка.
     * @throw cipher_error Если текст невалиден или его длина <= ключу.
     */
    std::wstring encrypt(const std::wstring& text);
    
    /**
     * @brief Расшифровывание текста.
     * @param text Зашифрованный текст.
     * @return Расшифрованная строка.
     * @throw cipher_error Если текст невалиден или его длина <= ключу.
     */
    std::wstring decrypt(const std::wstring& text);
};
