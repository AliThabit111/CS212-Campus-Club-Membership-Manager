#!/bin/bash
# بيبني البرنامج والـ unit tests ويشغل كل ملفات الاختبار ويحفظ النتايج في Tests/outputs
# التشغيل من فولدر المشروع:  bash Tests/run_all_tests.sh
set -e
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT/Source_Code"
g++ -std=c++11 -Wall -Wextra -pedantic *.cpp -o club_manager
echo "Built Source_Code/club_manager"

cd "$ROOT/Tests"
mkdir -p outputs
g++ -std=c++11 -Wall -Wextra -pedantic unit_tests.cpp \
    ../Source_Code/Records.cpp ../Source_Code/MemberList.cpp ../Source_Code/ClubList.cpp \
    ../Source_Code/MemberBST.cpp ../Source_Code/ApplicationQueue.cpp \
    ../Source_Code/ActionStack.cpp ../Source_Code/Sorting.cpp -o unit_tests
./unit_tests > outputs/unit_tests_output.txt && tail -1 outputs/unit_tests_output.txt

for f in inputs/*.txt; do
    name=$(basename "$f" .txt)
    ../Source_Code/club_manager < "$f" > "outputs/${name}_output.txt"
    echo "Ran $name -> outputs/${name}_output.txt"
done
