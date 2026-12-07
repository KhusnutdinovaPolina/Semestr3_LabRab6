#include "../include/QueryLoader.h"
#include <fstream>
#include <iostream>

std::vector<std::string> QueryLoader::loadQueries(const std::string& filename) {
    std::vector<std::string> queries;
    std::ifstream file(filename);
    if (!file.is_open()) return queries; //если файла нет, возвращаем пустой список

    std::string current_query, line;
    while (std::getline(file, line)) { //читаем файл построчно
        // Если строка начинается с "---", значит предыдущий запрос закончился
        if (line.rfind("---", 0) == 0) {
            if (!current_query.empty()) {
                queries.push_back(current_query); //сохраняем прошлый запрос
                current_query.clear(); //очищаем для нового
            }
        } else {
            current_query += line + "\n"; //добавляем строку к текущему запросу
        }
    }
    if (!current_query.empty()) queries.push_back(current_query); //добавляем последний
    return queries;
}