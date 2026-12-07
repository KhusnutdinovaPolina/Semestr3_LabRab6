#pragma once
#include <string>
#include <vector>
#include <libpq-fe.h> // Файл, который дает доступ к функциям PostgreSQL

class DBManager {
public:
    DBManager(const std::string& conninfo); //принимает строку подключения
    ~DBManager();
    // Главная функция: принимает SQL-запрос, возвращает таблицу данных
    std::vector<std::vector<std::string>> select(const std::string& query);
private:
    PGconn* conn_; // Указатель на структуру подключения к БД
};