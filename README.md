# Course Scheduling

## Team Members

- Usama Shmasneh
- Rawaa Hagrs

## Project Overview

Algorithms Course - Assignment 1.

This C++ project solves three course scheduling optimization problems using merge sort, greedy algorithms, and dynamic programming.

The project also includes independent exhaustive search algorithms and automated tests.

## Optimization Problems

### COUNT

Select the maximum number of non-overlapping courses in a single classroom.

Algorithm: Greedy selection by earliest finish time.

### ROOMS

Allocate all courses to the minimum possible number of classrooms without overlapping courses within the same classroom.

Algorithm: Greedy classroom allocation.

### ENROLLMENTS

Select non-overlapping courses in a single classroom while maximizing total enrollments.

Algorithm: Dynamic programming with backward search for the previous compatible course.

## Algorithm Complexity

| Algorithm | Time Complexity | Space Complexity |
|---|---|---|
| Merge Sort | O(n log n) | O(n) |
| COUNT, including sorting | O(n log n) | O(n) |
| ROOMS | O(n^2) | O(n) |
| ENROLLMENTS | O(n^2) | O(n) |
| Exhaustive COUNT | O(n^2 * 2^n) | O(1) |
| Exhaustive ROOMS | O(n^2 * B_n) | O(n) |
| Exhaustive ENROLLMENTS | O(n^2 * 2^n) | O(1) |

B_n represents the nth Bell number.

The analysis assumes constant-cost course record operations and identifier comparisons.

Exhaustive search is used only for testing inputs containing up to five courses.

## Project Structure

| File | Description |
|---|---|
| `Course.h` | Course data structure |
| `Algorithms.h` | Algorithm declarations |
| `Algorithms.cpp` | Algorithm implementations |
| `main.cpp` | Main application |
| `tests.cpp` | Automated tests |
| `doctest.h` | Single-header testing library |
| `CourseScheduling.slnx` | Visual Studio solution |
| `CourseScheduling.Tests/` | Testing project |
| `testdata/` | Input and expected output files |

## Development Environment

- Operating system: Windows
- IDE: Visual Studio Community 2026
- Compiler: Microsoft Visual C++ (MSVC)
- Compiler version: 19.51.36260.0
- MSBuild version: 18.10.1.42706
- Architecture: x64
- Build configuration: Debug
- Testing framework: doctest 2.5.0

## Build Instructions

Open `CourseScheduling.slnx` in Visual Studio.

Select the Debug configuration and x64 platform.

Build the solution using Ctrl + Shift + B.

Alternatively, use Developer PowerShell:

```powershell
msbuild .\CourseScheduling.slnx /t:Rebuild /p:Configuration=Debug /p:Platform=x64
```

The solution contains two separate executable projects that share the same Algorithms.cpp file.

## Running the Main Program

Set CourseScheduling as the startup project and press Ctrl + F5.

Alternatively, run:

```powershell
.\x64\Debug\CourseScheduling.exe
```

## Input Format

The first line contains the number of courses.

Each following line contains:

```text
id start finish enrollments
```

Times are represented as minutes from midnight.

Course identifiers must be unique and contain no spaces.

### Example Input

```text
3
Algorithms 540 600 4
Databases 600 660 4
Operating_Systems 540 660 11
```

### Example Output

```text
COUNT
2 8
Algorithms 540 600 4
Databases 600 660 4
ROOMS
2
1 Algorithms 540 600 4
1 Databases 600 660 4
2 Operating_Systems 540 660 11
ENROLLMENTS
1 11
Operating_Systems 540 660 11
```

## Input and Output Redirection

From Command Prompt, in the repository root:

```cmd
x64\Debug\CourseScheduling.exe < testdata\sample.in > "%TEMP%\CourseScheduling-sample.out"
```

Compare the actual output with the expected output:

```cmd
fc.exe /b testdata\sample.out "%TEMP%\CourseScheduling-sample.out"
```

## Running Automated Tests

Set CourseScheduling.Tests as the startup project and press Ctrl + F5.

Alternatively, use PowerShell:

```powershell
.\x64\Debug\CourseScheduling.Tests.exe
```

## Automated Test Coverage

- Empty input.
- Single course.
- Adjacent courses.
- Overlapping courses.
- Equal start and finish times.
- Deterministic sorting and tie-breaking.
- Different optimization objectives.
- Previous compatible course detection.
- Classroom reuse.
- Large enrollment values.
- Randomized exhaustive comparisons.
- Inputs exceeding the exhaustive search limit.
- Preservation of original course records.
- Schedule validity.

## Randomized Testing

| Parameter | Value |
|---|---|
| Random seed | 2026 |
| Random generator | std::mt19937 |
| Input sizes | 0 to 5 courses |
| Inputs per size | 100 |
| Total generated inputs | 600 |
| Start times | 0 to 80 minutes |
| Course durations | 10 to 50 minutes |
| Enrollments | 1 to 30 per course |
| Exhaustive optimality comparisons | 1800 |

## Test Results

| Test category | Passed | Failed |
|---|---:|---:|
| Doctest test cases | 13 | 0 |
| Doctest assertions | 20870 | 0 |
| Input/output comparisons | 4 | 0 |

All four input/output test cases passed:

- sample
- empty
- ties
- large

The output files were compared byte by byte.

Passing the automated tests provides evidence of correctness but does not replace mathematical correctness proofs.

## Dependencies

The project uses the C++ standard library.

The automated testing project uses doctest 2.5.0, included as a single header file.

Doctest repository: https://github.com/doctest/doctest

No external package installation is required.
