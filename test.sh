#!/bin/bash
set -eu

mkdir -p testcase
trap 'rm -f main naive' EXIT

g++ -std=gnu++23 -O2 -Wall -Wextra -I ./ac-library main.cpp -o main
g++ -std=gnu++23 -O2 -Wall -Wextra -I ./ac-library naive.cpp -o naive

for ((i=1;;i++)); do
    python3 testcase/generate.py > testcase/input.txt
    ./main < testcase/input.txt > testcase/main.txt
    ./naive < testcase/input.txt > testcase/naive.txt

    diff -w testcase/main.txt testcase/naive.txt > /dev/null ||
        { echo "不一致: test $i"; exit 1; }

    echo "test $i: OK"
done
