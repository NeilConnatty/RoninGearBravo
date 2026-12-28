cmake_minimum_required(VERSION 3.28)
project(SamuraiActionGame LANGUAGES CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.0.2
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
FetchContent_MakeAvailable(SFML)

FetchContent_Declare(
    LDtkLoader
    GIT_REPOSITORY https://github.com/NeilConnatty/LDtkLoader.git
    GIT_TAG EntityRef-get
)
FetchContent_MakeAvailable(LDtkLoader)

FetchContent_Declare(
    doctest
    GIT_REPOSITORY https://github.com/doctest/doctest.git
    GIT_TAG v2.5.3
)
FetchContent_MakeAvailable(doctest)

include(CTest)

add_executable(action-game-tests src/test/test.cpp src/MathUtils.cpp)
target_compile_features(action-game-tests PRIVATE cxx_std_17)
set_target_properties(action-game-tests PROPERTIES CXX_EXTENSIONS ON)
target_link_libraries(action-game-tests PUBLIC doctest::doctest SFML::Graphics)

include("${doctest_SOURCE_DIR}/scripts/cmake/doctest.cmake")
doctest_discover_tests(action-game-tests)

include_directories(include)
add_executable(action-game src/main.cpp src/Player.cpp src/Level.cpp src/Game.cpp src/Enemy.cpp src/MathUtils.cpp
    src/Entity.cpp)
target_compile_features(action-game PRIVATE cxx_std_17)
set_target_properties(action-game PROPERTIES CXX_EXTENSIONS ON)
target_link_libraries(action-game PRIVATE LDtkLoader::LDtkLoader SFML::Graphics doctest::doctest)

set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT action-game)
