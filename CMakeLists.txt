cmake_minimum_required(VERSION 3.12...3.31)
project(foodgram CXX)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(DownloadUserver)

find_package(userver COMPONENTS core postgresql grpc QUIET)
if(NOT userver_FOUND)
  # Tries TRY_DIR first, falls back to downloading userver from GitHub using CPM.
  download_userver(TRY_DIR third_party/userver VERSION 2.8)
endif()

userver_setup_environment()

# Ищет все cpp & hpp только в папках -> /*/
file(GLOB_RECURSE SOURCES 
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/**/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/**/*.hpp
)
# file(GLOB_RECURSE UNIT_TEST_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/src/*_test.cpp)
list(REMOVE_ITEM SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp)
list(
    REMOVE_ITEM SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/src/hello.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/hello.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/hello_client.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/hello_client.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/hello_test.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/hello_benchmark.cpp # тут забыл дописать .cpp и CMake игнорировал этот файл, то есть не исключал его из SOURCES

)

add_library(${PROJECT_NAME}_objs OBJECT ${SOURCES})
#Старый способ который глобально для всех файлов добавляет путь к этой библиотеке 
#include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)#
target_include_directories(${PROJECT_NAME}_objs PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

# My changes: adding JWT lib
set(CPP_JWT_BUILD_TESTS OFF)
set(CPP_JWT_BUILD_EXAMPLES OFF)
add_subdirectory(third_party/cpp-jwt)

# My changes: linking JWT with others
target_link_libraries(${PROJECT_NAME}_objs PUBLIC cpp-jwt)
# # # # # # # # # # # # # #
# file(GLOB SQL_FILES CONFIGURE_DEPENDS src/db/*.sql)
# userver_add_sql_library(
#     ${PROJECT_NAME}_sql
#     NAMESPACE foodgram
#     OUTPUT_DIR ${CMAKE_CURRENT_BINARY_DIR}
#     SQL_FILES ${SQL_FILES}
# )
userver_add_sql_library(
    ${PROJECT_NAME}_sql
    NAMESPACE foodgram
    OUTPUT_DIR ${CMAKE_CURRENT_BINARY_DIR}
    SQL_FILES src/db/*.sql
)

target_link_libraries(${PROJECT_NAME}_objs PUBLIC ${PROJECT_NAME}_sql)

target_link_libraries(${PROJECT_NAME}_objs PUBLIC userver::postgresql userver::grpc)

# Create a proto library with userver extensions
# userver_add_grpc_library(${PROJECT_NAME}_proto PROTOS handlers/hello.proto)
# target_link_libraries(${PROJECT_NAME}_objs PUBLIC ${PROJECT_NAME}_proto)
# 

# The Service
add_executable(${PROJECT_NAME} src/main.cpp)
target_link_libraries(${PROJECT_NAME} PRIVATE ${PROJECT_NAME}_objs)


# Unit Tests
# add_executable(${PROJECT_NAME}_unittest
#     src/hello_test.cpp
# )
# target_link_libraries(${PROJECT_NAME}_unittest PRIVATE ${PROJECT_NAME}_objs userver::utest)
# add_google_tests(${PROJECT_NAME}_unittest)


# Benchmarks
# add_executable(${PROJECT_NAME}_benchmark
#     src/hello_benchmark.cpp
# )
# target_link_libraries(${PROJECT_NAME}_benchmark PRIVATE ${PROJECT_NAME}_objs userver::ubench)
# add_google_benchmark_tests(${PROJECT_NAME}_benchmark)


# Functional Tests
userver_testsuite_add_simple()


# Install
include(GNUInstallDirs)

if(DEFINED ENV{PREFIX})
  message(STATUS "Set install prefix: $ENV{PREFIX}")
  file(TO_CMAKE_PATH "$ENV{PREFIX}" PREFIX_PATH)
  set(CMAKE_INSTALL_PREFIX "${PREFIX_PATH}")
endif()
 
file(GLOB CONFIGS_FILES ${CMAKE_CURRENT_SOURCE_DIR}/configs/*.yaml ${CMAKE_CURRENT_SOURCE_DIR}/configs/*.json)

install(TARGETS ${PROJECT_NAME} DESTINATION ${CMAKE_INSTALL_BINDIR} COMPONENT ${PROJECT_NAME})
install(FILES ${CONFIGS_FILES} DESTINATION ${CMAKE_INSTALL_SYSCONFDIR}/${PROJECT_NAME} COMPONENT ${PROJECT_NAME})
