# Task B — Счастье

This repository contains a C++17 heuristic solution for Task B.

## Files

- `solutions/solution.cpp` — standalone program. It reads one test case from standard input and prints a deployment schedule.

## Build

```bash
g++ -std=c++17 -O2 -pipe -static -s -o solution solutions/solution.cpp
```

## Run

```bash
./solution < input.txt > output.txt
```

## Important

The contest statement requires one solution file for each test case, with filenames and placement determined by the original starter repository's `README.md` and `solutions/` templates. Those original templates were not included with the problem statement provided here. Therefore `solutions/solution.cpp` is a generic standalone solution file, not a verified replacement for the contest's per-test-case template files. Copy it to each required filename only if the starter repository confirms that all cases accept the same C++ interface.

The algorithm is greedy: on each day it selects feasible deployments by marginal weighted happiness per downloaded megabyte. It respects release dates, per-device update limits, per-device/day class uniqueness, per-device update uniqueness, daily server capacity, and daily per-house capacity. It is a heuristic and does not guarantee a globally optimal score.
