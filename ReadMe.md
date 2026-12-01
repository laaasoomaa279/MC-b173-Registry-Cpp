# MC-b173-Registry-Cpp

We create an independent and zero-dependency static game database module written in **C++20**, exposed via a pure **C ABI**

This repository serves as the isolated data and rules backbone for a modular reconstruction of **MC b173**

Its purpose is to hold everything that exists in MC b173 (materials, blocks, tools, mining math, crafting recipes, and furnace smelting/fuel) as read-only static tables, so that Physics, World generation, Renderer, World simulation, Entities, and Network can all query the exact same numbers in $O(1)$ without duplicating a single magic constant or allocating a single byte on the heap

## 1. To understand

This Module is an isolated and closed module, and has **zero third-party libraries** (and even zero dynamic allocations, zero disk I/O, and zero mutable global state...)

### What is Inside (`src/`)
* **Materials Registry:** defines all 28 b173 physical materials (solid, liquid, flammable, replaceable, tool requirement, and piston push/break/block reactions)
* **Blocks Registry (IDs `0..96`):** static definitions for all 97 b173 blocks from Air (`0`) to Trapdoor (`96`), including hardness, blast resistance, light emission/opacity, slipperiness, flammability, `terrain.png` face/metadata texture resolution, physical collision boxes vs. visual selection boxes, and loot drops
* **Items & Records Registry (IDs `256..359` & `2256..2257`):** compact dense lookup table for all tools, armor, food (non-stackable b173 rules), dyes, buckets, and the two music discs (`13` and `cat`), along with `gui/items.png` icon resolution
* **Mining & Harvest Math:** exact b173 dig speed multipliers, tool tier harvest checks, water/airborne penalties, and break time in ticks
* **Crafting & Furnace Engine:** 2x2 and 3x3 shaped (with offset and horizontal mirroring) and shapeless recipe matching, plus furnace smelting outputs and fuel burn durations

### What is Excluded
* **ANYTHING RELATED TO PLATFORM/ASSETS/WORLD/... AND DOESN'T HELP IN STATIC REGISTRY DATA**

## 2. Screenshots

### C11 ABI, Exhaustive Data & Adversarial Matrix Tests
![C11 ABI & Unit Tests Summary](Screenshots/pic1.png)

### Literal Block & Item Profile Cards (`test_inspect`)
![Block Profile Cards - Part 1](Screenshots/pic2.png)

![Block & Item Profile Cards - Part 2](Screenshots/pic3.png)

### Reverse Recipe Lookup & Round-Trip Crafting Matrices
![Reverse Recipe Lookup](Screenshots/pic4.png)

### Multi-State Blocks & Mining Break-Ticks Matrix
![Cake & Snow Layer State Matrices](Screenshots/pic5.png)

![Break Ticks Matrix](Screenshots/pic6.png)

> **NOTE:** This project is an independent "clean-room" reconstruction and does not include any copyrighted assets belonging to Mojang Studios or Microsoft

## 3. Module Structure

```text
MC-b173-Registry-Cpp/
├── include/
│   └── registry.h
├── Screenshots/
├── src/
│   ├── api.cpp
│   ├── blocks_rules.cpp
│   ├── blocks_table.cpp
│   ├── craft_matcher.cpp
│   ├── internal.hpp
│   ├── items_table.cpp
│   ├── materials.cpp
│   ├── mining.cpp
│   ├── recipes_shaped.cpp
│   └── recipes_shapeless.cpp
├── tests/
│   ├── test_blocks_items.cpp
│   ├── test_c_abi.c
│   └── test_crafting_mining.cpp
│   ├── test_inspect.cpp
├── .gitignore
├── CMakeLists.txt
├── LICENSE
└── README.md
```

## 4- How to Build
```
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure -V
```
