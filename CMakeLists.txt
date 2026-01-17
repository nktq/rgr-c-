cmake_minimum_required(VERSION 4.0)
project(rgrc)

set(CMAKE_CXX_STANDARD 20)

add_executable(rgrc
        main.cpp
        role.cpp
        role.h
        auth.cpp
        auth.h
        user.cpp
        user.h
        logger.cpp
        logger.h
        utils.cpp
        utils.h
        admin.cpp
        admin.h
        player.cpp
        player.h
        income.cpp
        income.h
        user_menu.cpp
        user_menu.h
        admin_menu.cpp
        admin_menu.h
)
