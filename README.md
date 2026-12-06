# Stack Applications in C++

C++ stack exercises for expression processing and iterative maze traversal.

**Türkçe:** İfade dönüşümü/değerlendirme ve yığın ile labirent arama uygulamaları.

## Technology

C++ · STL stack · Vectors · Backtracking

## What it demonstrates

- Explore expression conversion and stack-based evaluation.
- Traverse a 5×5 maze using an explicit stack and visited cells.
- Separate expression and maze programs into independent source files.

## Getting started

Use a C++ compiler. From the repository root:

```sh
g++ -std=c++11 -Wall -Wextra "Stack.cpp" -o stack_demo
./stack_demo
```

On Windows, the executable is normally `stack_demo.exe`. Compile examples separately when they each define `main()`.

For the maze example, compile `2DLabirant.cpp` separately.

## Code map

- [`Stack.cpp`](<Stack.cpp>): expression-oriented stack examples
- [`2DLabirant.cpp`](<2DLabirant.cpp>): iterative maze search

## Current scope

Educational examples with fixed inputs. They are not a general-purpose parser or configurable maze application.
