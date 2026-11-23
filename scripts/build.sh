#!/usr/bin/bash

cmake -G Ninja -B build -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_C_COMPILER=clang -DCMAKE_BUILD_TYPE=Debug -DBUILD_TESTING=OFF

cmake --build build

cp ./build/compile_commands.json .
