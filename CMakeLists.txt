cmake_minimum_required(VERSION 3.25)
project(
        HorsePower
        VERSION 1.3.3
        LANGUAGES CXX)
set(PROJECT_LICENSE "AGPL-3.0")
set(PROJECT_FRIENDLY_NAME ${PROJECT_NAME})
set(PROJECT_LONG_NAME "Horsepower SKSE Plugin")
set(PROJECT_AUTHOR "Tsptds")
set(PROJECT_DESCRIPTION ${PROJECT_LONG_NAME})
set(PROJECT_COPYRIGHT "Copyright")

# CommonLibSSE-NG feature switches (REX comes from commonlib-shared).
# Each one needs the matching commonlib-shared feature in vcpkg.json.
set(COMMONLIB_INI ON CACHE BOOL "Enable REX::INI settings support")
set(COMMONLIB_JSON OFF CACHE BOOL "Enable REX::JSON settings support")
set(COMMONLIB_TOML OFF CACHE BOOL "Enable REX::TOML settings support")

list(APPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/cmake")
include(GNUInstallDirs)
include(addpluginsources)
include(pluginconfig)
include(plugintarget)
include(pluginpackage)
include("${PROJECT_SOURCE_DIR}/local.cmake" OPTIONAL)

######## dependencies
set(Boost_NO_WARN_NEW_VERSIONS 1)
set(Boost_USE_STATIC_LIBS ON)
set(Boost_USE_MULTITHREADED  ON)
find_package(Boost CONFIG REQUIRED COMPONENTS)
if(Boost_FOUND)
    target_link_libraries(${PROJECT_NAME} PRIVATE ${Boost_LIBRARIES})
    target_include_directories(${PROJECT_NAME} PRIVATE ${Boost_INCLUDE_DIRS})
endif()

# find_library(DETOURS_LIBRARY detours REQUIRED)
# target_include_directories(${PROJECT_NAME} PRIVATE ${DETOURS_INCLUDE_DIRS})
# target_link_libraries(${PROJECT_NAME} PRIVATE ${DETOURS_LIBRARY})