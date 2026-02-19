# Armor Generator | CMPM147 Affix Tiny Generator
## Overview

A procedural armor generator that creates unique equipment names by combining weighted prefixes and suffixes based on rarity tiers. The generator uses a weighted probability system where the rarity tier parameter influences the likelihood of higher-tier affixes appearing, which creates a progression from common to legendary items.

---

## Files

1. `generator.h` - Function declarations for the armor generation system.
2. `generator.cpp` - Implementation file containing hardcoded affix data, weighted selection algorithms, and armor name generation logic.
3. `main.cpp` - Main program that runs five test cases demonstrating different rarity tiers.
4. `makefile` - Executable file generated when running make or compiling manually.
5. `armor_generator` - File the program builds to.
6. `armor_examples.txt` - Output file.

---

## Usage

Example files `armor_generator` and `armor_examples.txt` are provided. Otherwise run the following:
1. `make clean`
2. `make`
3. `make run`
---
To view the files:
1. `./armor_generator` in the terminal after running `make`.
2. Manually open `armor_examples.txt`.