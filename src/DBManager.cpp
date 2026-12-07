#include "DBManager.h"
#include <iostream>
#include <iomanip>
#include <string>

// Вспомогательная функция: считает количество символов в строке, а не байт - красивый вывод
size_t utf8_length(const std::string& str) {
    size_t len = 0;
    for (size_t i = 0; i < str.length(); ) {
        unsigned char c = str[i];
        if (c < 0x80) i += 1;       // ASCII (1 байт)
        else if (c < 0xE0) i += 2;  // 2-байтовый символ
        else if (c < 0xF0) i += 3;  // 3-байтовый символ (русские буквы)
        else i += 4;                // 4-байтовый символ (смайлики и т.д.)
        len++;
    }
    return len;
}

// Вспомогательная функция: печатает строку и добивает пробелами до нужной ширины
void printCell(const std::string& text, int width) {
    std::cout << text;
    size_t len = utf8_length(text);
    if (len < (size_t)width) {
        std::cout << std::string(width - len, ' ');
    }
    std::cout << " | ";
}

//Подключение
DBManager::DBManager(const std::string& conninfo) {
    conn_ = PQconnectdb(conninfo.c_str()); //пытаемся подключиться
    if (PQstatus(conn_) != CONNECTION_OK) {
        std::cerr << "Ошибка подключения: " << PQerrorMessage(conn_) << "\n";
        PQfinish(conn_);
        exit(1);
    }
    std::cout << "Подключено к PostgreSQL!\n";
}

//Отключаемся, закрываем соединение
DBManager::~DBManager() { PQfinish(conn_); }

//Select
std::vector<std::vector<std::string>> DBManager::select(const std::string& query) {
    std::vector<std::vector<std::string>> result;
    PGresult* res = PQexec(conn_, query.c_str()); //отправляем sql в базу

    //проверяем, что запрос прошёл успешно
    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        std::cerr << "Ошибка SELECT: " << PQerrorMessage(conn_) << "\n";
        PQclear(res);
        return result;
    }

    int rows = PQntuples(res); //сколько строк вернула база
    int cols = PQnfields(res); //сколько колонок вернула база
    int colWidth = 22; // Ширина каждой колонки

    // Печать заголовков
    for (int j = 0; j < cols; ++j) {
        printCell(PQfname(res, j), colWidth);
    }
    std::cout << "\n";

    // Печать разделительных линий
    for (int j = 0; j < cols; ++j) {
        std::cout << std::string(colWidth, '-') << "-+-";
    }
    std::cout << "\n";

    // Печать данных
    for (int i = 0; i < rows; ++i) {
        std::vector<std::string> row;
        for (int j = 0; j < cols; ++j) {
            std::string val = PQgetvalue(res, i, j); //достаём текст
            printCell(val, colWidth);
            row.push_back(val);
        }
        std::cout << "\n";
        result.push_back(row);
    }

    PQclear(res); //очистка памяти
    return result;
}