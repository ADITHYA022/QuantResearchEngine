
cmake_minimum_required(VERSION 3.20)

project(QuantitativeModelToolkit)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(QuantToolkit
    src/main.cpp
    src/CSVReader.cpp
    src/Returns.cpp
    src/Statistics.cpp
    src/MovingAverage.cpp
    src/Volatility.cpp
    src/Regression.cpp
    src/MonteCarlo.cpp 
    src/CSVExporter.cpp
)

target_include_directories(QuantToolkit PRIVATE
    ${CMAKE_SOURCE_DIR}/include
)
