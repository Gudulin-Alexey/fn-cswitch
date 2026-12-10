cmake_minimum_required(VERSION 3.28)
project(fn-cswitch
    VERSION 1.0.0
    LANGUAGES CXX
)

list(APPEND SOURCES
    main.cpp       
)
add_executable(${PROJECT_NAME} ${SOURCES})

find_library(FRAMEWORK_CoreGraphics CoreGraphics REQUIRED)
find_library(FRAMEWORK_CoreFoundation CoreFoundation REQUIRED)
find_library(FRAMEWORK_Carbon Carbon REQUIRED)


target_link_libraries(${PROJECT_NAME} 
    PRIVATE 
        ${FRAMEWORK_CoreGraphics} 
        ${FRAMEWORK_CoreFoundation}
        ${FRAMEWORK_Carbon}
)
