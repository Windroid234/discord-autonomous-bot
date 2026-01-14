cmake_minimum_required(VERSION 3.20)

project(AutonomousDiscord LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(cpr CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)

add_executable(AutonomousDiscord 
    src/main.cpp 
    src/agent_body.cpp
    src/agent_brain.cpp
    src/agent_loop.cpp
    src/agent_memory.cpp
)

target_link_libraries(AutonomousDiscord PRIVATE cpr::cpr nlohmann_json::nlohmann_json)
