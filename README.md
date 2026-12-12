# mini_stl

Small from-scratch C++17 implementations of standard-library pieces, written
to learn RAII, the Rule of Five, templates and move semantics.

## Contents

- `MyString.cpp`: owning `char*` string with copy/move constructors and
  copy/move assignment (`noexcept` moves).
- `MyVector.cpp`: `MyVector<T>` class template with capacity-doubling growth.
  Work in progress.

## Build

```bash
g++ -std=c++17 -Wall -Wextra MyString.cpp -o mystring && ./mystring
g++ -std=c++17 -Wall -Wextra MyVector.cpp -o myvector && ./myvector
```

## Status

Work in progress. Still to do: move the code into headers, add tests and a
CMake build, and finish `MyVector` (copy/move operations, `push_back(T&&)`).
