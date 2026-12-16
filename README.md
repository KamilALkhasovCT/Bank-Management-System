# Bank Management System

**CSCI 377 · Computer Algorithms · John Jay College of Criminal Justice**  
Kamil Alkhasov and Akhter Tanzina

This C++17 console program manages customer records in a CSV file. It lets a user add, delete, update and find customers, compare three sorting algorithms, and calculate average balances by location or gender. Searching runs two algorithms on the same ID and checks that both return the same record.

[Read the project report](docs/Report.md) · [View the source](main.cpp) · [Inspect the fictional sample](accounts.csv)

## Run the demo

Download and extract the repository. Keep the terminal in the folder containing both `main.cpp` and `accounts.csv`. The program uses only the C++ standard library. Edits overwrite the local CSV, so keep a clean copy for repeat demonstrations.

### Windows

1. Install Visual Studio with Desktop development with C++.
2. Open Developer Command Prompt for Visual Studio and use `cd` to enter the extracted folder.
3. Compile and run with these commands.

```bat
cl /std:c++17 /EHsc /O2 main.cpp /Fe:bank.exe
bank.exe
```

The included Visual Studio project targets toolset v145. The command above also works with other recent MSVC toolsets that support C++17.

### Linux or macOS

1. Install a modern C++17 compiler with filesystem support.
2. Open a terminal in the extracted folder.
3. Compile and run.

```sh
g++ -std=c++17 -O2 main.cpp -o bank
./bank
```

## Try it with five fictional customers

Enter each item in order, pressing Enter after each one. Timing values vary by machine.

| Menu input | Expected result |
|---|---|
| 4 → C002 | Both searches find C002 in MUMBAI with INR 1500.50 |
| 4 → C999 | Both searches report no match |
| 5 | All three sorts agree. The program writes C001 through C005 to sorted_customers.csv |
| 6 → 1 → MUMBAI | Two matches with an average balance of INR 2000.00 |
| 6 → 2 → F | Three matches with an average balance of INR 1066.83 |
| 7 | Exit |

Options 1, 2 and 3 add, delete and update a customer. Statistics export matching rows to location_matches.csv or gender_matches.csv. Only use fictional data in this classroom demo.

## Algorithm comparison

| Algorithm | How it works | Time |
|---|---|---|
| Linear search | Checks rows in storage order | O(n) worst case |
| Binary search | Halves the range of a sorted position index | O(log n) worst case after indexing |
| Merge sort | Merges sorted halves to build the index | O(n log n) |
| Quicksort | Partitions positions around the middle ID | O(n log n) average, O(n²) worst case |
| Heapsort | Builds a max heap and repeatedly moves the largest ID to the end | O(n log n) |

The initial index and each rebuild after an edit cost O(n log n). The sort comparison starts each method with the same shuffled positions. It verifies that the results match before writing the output. The report describes earlier large-data experiments. The small public sample illustrates correctness and cannot reproduce those timings.
