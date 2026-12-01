cmake_minimum_required(VERSION 3.20)
project(GenshinTDD_CPP LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(CURL REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)
find_package(cpr CONFIG REQUIRED)

add_library(genshin_core
    src/ApiClient.cpp
    src/PortraitCache.cpp
    src/Character.cpp
    src/Battle.cpp
    src/CharacterFactory.cpp
    src/CommandProcessor.cpp
)

target_include_directories(genshin_core PUBLIC include)

target_link_libraries(genshin_core PUBLIC
    CURL::libcurl
    nlohmann_json::nlohmann_json
    cpr::cpr
)

add_executable(genshin_app src/main.cpp)
target_link_libraries(genshin_app PRIVATE genshin_core)

enable_testing()

add_executable(genshin_tests tests/tests.cpp)
target_link_libraries(genshin_tests PRIVATE genshin_core)

add_test(NAME GenshinTests COMMAND genshin_tests)
# Graphical Windows application
if(WIN32)
    add_executable(genshin_gui WIN32 src/gui.cpp)
    target_link_libraries(genshin_gui PRIVATE
        genshin_core
        user32
        gdi32
        gdiplus
    )
endif()


