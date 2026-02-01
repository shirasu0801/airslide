cmake_minimum_required(VERSION 3.16)
project(AirHockey)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ソースファイル
set(SOURCES
    src/wasm/AirHockeyEngine.cpp
)

# 実行ファイル
add_executable(airhockey ${SOURCES})

# Emscripten設定
if(EMSCRIPTEN)
    set(CMAKE_EXECUTABLE_SUFFIX ".js")

    set_target_properties(airhockey PROPERTIES
        LINK_FLAGS "-s WASM=1 \
                    -s MODULARIZE=1 \
                    -s EXPORT_NAME='createAirHockeyModule' \
                    -s ENVIRONMENT='web' \
                    -s ALLOW_MEMORY_GROWTH=1 \
                    -s NO_EXIT_RUNTIME=1 \
                    --bind \
                    -O2"
    )

    # 出力ディレクトリ
    set_target_properties(airhockey PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/web/wasm"
    )
endif()

# インクルードディレクトリ
target_include_directories(airhockey PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)
