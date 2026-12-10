cmake_minimum_required(VERSION 3.28)
project(fn-cswitch
    VERSION 1.0.0
    LANGUAGES CXX
)

if(CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT AND NOT "$ENV{HOME}" STREQUAL "")
    set(CMAKE_INSTALL_PREFIX "$ENV{HOME}/.local" CACHE PATH "Install path prefix" FORCE)
endif()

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

install(TARGETS ${PROJECT_NAME} RUNTIME DESTINATION bin)

option(FN_CSWITCH_INSTALL_LAUNCH_AGENT "Install and start the user LaunchAgent" ON)
if(FN_CSWITCH_INSTALL_LAUNCH_AGENT)
    install(SCRIPT "${CMAKE_CURRENT_SOURCE_DIR}/cmake/install-launch-agent.cmake")
endif()
