#!/bin/bash
# Run from the project folder:  bash Tests/run_all_tests.sh
set -e
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT/Source_Code"
g++ -std=c++11 -Wall -Wextra -pedantic club_manager.cpp -o club_manager
cd "$ROOT/Tests"
mkdir -p outputs
for f in inputs/*.txt; do
    name=$(basename "$f" .txt)
    ../Source_Code/club_manager < "$f" > "outputs/${name}_output.txt"
    echo "Ran $name"
done
