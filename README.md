# f1-stint-core

C++17 command-line tool for analysing Formula 1 race stint pace and compound tyre degradation from lap-level CSV data.

## What it does

1. Parses lap timing records from CSV into typed `Lap` structs with column and type validation.
2. Filters out non-representative laps: lap 1 (standing start), pit-in laps, pit-out laps, and any lap where `track_status != 1` (Safety Car, VSC, or red flag).
3. Applies a linear fuel-burn correction to normalise laps to an empty-tank baseline:

```text
corrected_time = raw_lap_time - (total_race_laps - lap_number) * fuel_sec_per_lap
```

4. Groups clean laps by driver and stint, then fits an ordinary least squares (OLS) linear regression of fuel-corrected lap time against tyre age (`lap_number - first_clean_lap_in_stint`) to estimate degradation in seconds per lap.

## Build and test

Requires CMake 3.16+ and a C++17 compiler (GCC, Clang, or MSVC).

Windows (MSYS2 / MinGW with Ninja):

```powershell
cmake -B build -G Ninja
cmake --build build
ctest --test-dir build --output-on-failure
.\build\f1-stint-core.exe data\sample_race.csv 57
```

Linux / macOS:

```bash
cmake -B build
cmake --build build
ctest --test-dir build --output-on-failure
./build/f1-stint-core data/sample_race.csv 57
```

## Sample output

```text
Loaded 17 total laps | Race distance: 57 laps | Fuel effect: 0.060 s/lap

Driver  Stint  Compound   Clean Laps   Fastest (s)   Avg Corr (s)   Deg (s/lap)
--------------------------------------------------------------------------------
NOR     1      SOFT                4        94.750         91.765        +0.220
VER     1      MEDIUM              4        95.410         92.264        +0.107
VER     2      HARD                4        94.610         91.810        +0.070
```

## Input CSV schema

```text
driver,lap_number,stint,compound,lap_time_sec,is_pit_in,is_pit_out,track_status
```

`track_status` follows FIA/FastF1 codes (`1` = green flag, `4` = Safety Car, `6` = Virtual Safety Car).

## Planned extensions

- Python ingestion script using FastF1 / OpenF1 to export real Grand Prix sessions directly into this CSV schema.
- Traffic / dirty-air flagging based on gap to the car ahead.
- Multi-stint pit-window crossover calculator.
