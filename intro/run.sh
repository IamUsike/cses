#!/bin/bash
g++ -std=c++17 -O2 -o sol missing_number.cpp || exit 1
for f in tests/*.in; do
  n=${f%.in}
  if ./sol <"$f" | diff -qbB - "$n.out" >/dev/null; then
    echo "$(basename $n): ok"
  else
    echo "$(basename $n): FAIL"
  fi
done
