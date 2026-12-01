#!/bin/sh
# usage: ./run.sh <day>
set -e
day=${1:?usage: ./run.sh <day>}
mkdir -p build
clang++ "day$day.cpp" -o "build/day$day" -std=c++26 -Wall -fconstexpr-steps=100000000 -Wno-c23-extensions
"./build/day$day"
