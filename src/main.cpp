#include "DBManager.h"
#include "QueryLoader.h"
#include <iostream>

int main() {
    //подключаемся к базе
    std::string conninfo = "host=localhost port=5432 dbname=library_db user=postgres password=80118143";

    DBManager db(conninfo);

    //загружаем запросы из файла
    auto queries = QueryLoader::loadQueries("queries.sql");

    if (queries.empty()) {
        std::cerr << "Файл queries.sql не найден!\n";
        return 1;
    }

    //проходимся по каждому запросу
    for (size_t i = 0; i < queries.size(); ++i) {
        std::cout << "\n=== ЗАПРОС #" << (i + 1) << " ===\n";
        db.select(queries[i]); // Просто вызываем, он сам всё красиво напечатает
    }
    return 0;
}
