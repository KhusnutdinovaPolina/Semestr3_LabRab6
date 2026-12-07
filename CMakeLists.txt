cmake_minimum_required(VERSION 3.16)
project(LabRab6_sem3)

set(CMAKE_CXX_STANDARD 20)

include_directories("/cygdrive/c/Program Files/PostgreSQL/16/include")
link_directories("/cygdrive/c/Program Files/PostgreSQL/16/lib")

include_directories(include)

add_executable(LabRab6_sem3
        src/main.cpp
        src/DBManager.cpp
        src/QueryLoader.cpp
)
target_link_libraries(LabRab6_sem3 PRIVATE pq)
