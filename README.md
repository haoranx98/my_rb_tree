# MyRBTree

A C++17 Red-Black Tree implementation.

## Build

```bash
cmake -B build -G Ninja
cmake --build build
```

## Test

```bash
cmake -B build -G Ninja -DBUILD_TESTS=ON
cmake --build build
./build/rb_tree_tests
```

## Documentation

```bash
cmake --build build --target doc
```

Output: `build/docs/html/index.html`
