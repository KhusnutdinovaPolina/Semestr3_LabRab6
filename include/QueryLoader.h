#pragma once
#include <string>
#include <vector>

class QueryLoader {
public:
    // Принимает имя файла и возвращает список строк (запросов)
    static std::vector<std::string> loadQueries(const std::string& filename);
};