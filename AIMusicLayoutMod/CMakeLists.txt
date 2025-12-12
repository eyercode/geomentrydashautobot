cmake_minimum_required(VERSION 3.21)
project(ai_music_layout_generator)

# Set up Geode SDK
add_subdirectory($ENV{GEODE_SDK} geode)

# Enable C++20 and set standards
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Create the mod library
geode_mod(
    TARGET ai_music_layout_generator
    VERSION 1.0.0
    DEVELOPER YourName
    DESCRIPTION "Generates rhythm-synced level layouts from music files using AI analysis"
    INJECT_PAYLOAD ON
)

target_sources(ai_music_layout_generator PRIVATE
    src/main.cpp
)