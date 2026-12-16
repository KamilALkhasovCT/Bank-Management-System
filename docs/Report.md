# Bank Management System

**CSCI 377 · Computer Algorithms · John Jay College of Criminal Justice**  
Kamil Alkhasov and Akhter Tanzina

[Repository and run instructions](../README.md)

> Post-submission edition for code review. This version expands the pseudocode and challenges. The experimental results come from the course report. The repository includes five fictional records for demonstration.

## Abstract

This project is a C++ bank customer management program that works with a large CSV dataset. The goal was to make it easier to add, delete, update, and find customer records while comparing algorithms from class. The original data contained repeated customers and transaction information. We prepared a working dataset with 882,600 unique customers and kept five fields: customer ID, date of birth, gender, location, and balance. The program stores these records in a vector and saves successful edits back to the dataset. Search runs both linear and binary search for the same ID. Sort compares merge sort, quicksort, and heapsort using the same starting order. Bank Statistics reports customer counts and average balances by gender or location. Additional timing tests showed that binary search used much less time than a full linear scan as the input grew. The sorting methods also took longer on larger inputs, although their exact times depended on memory access and the test environment. The project helped connect algorithm complexity with a working program and showed why data preparation and input checks matter.

## 1. Introduction

### 1.1 Problem Statement

A large customer file is difficult to manage by hand. Repeated customer IDs can also produce incorrect counts or make an update ambiguous. Our program gives the user a menu for finding and editing one customer by ID. It also provides simple summaries of customer locations and balances.

### 1.2 Project Objectives

- Prepare a five-column dataset with one record per customer ID.

- Support adding, deleting, updating, and saving customer records, with checks for duplicate IDs and invalid balances.

- Compare two search methods and three sorting methods, and produce gender and location statistics.

## 2. System Architecture

### 2.1 Data Structures Used

| Data Structure | Role in System | Justification & Key Complexity |
|---|---|---|
| Customer struct | Stores the five fields for one person. | Keeps related values together. Reading one field is O(1). |
| Vector of customers | Holds all loaded records. | O(1) indexed access, amortized O(1) append, O(n) erase. |
| Vector of positions | Sorted search index and sorting input. | O(1) access to a position, O(n) storage. |
| Set of IDs | Detects duplicates while loading. | Lookup and insertion are O(log n). |
| Map of groups | Counts and balances by gender or location. | Lookup and insertion are O(log(g + 1)). |
| Heap over positions | Supports heapsort. | O(n) build and O(log n) removal. |

### 2.2 Module / Component Description

Data input and storage — load(), splitCsv(), and save() read customer records, handle quoted CSV fields, and save successful changes.

Customer management — edit() handles Add, Delete, and Update. It uses the customer ID to locate a record and validates the new input.

Search and sorting — search(), mergeSort(), quickSort(), and compareSorts() find customers and compare runtimes. Bank Statistics uses statistics() and locationOverview() to count groups and calculate average balances.

## 3. Algorithm Design

### 3.1 Algorithm Selection & Rationale

Linear and binary search — Linear search is simple and works on the stored order. Binary search reduces the number of comparisons by using an index sorted by customer ID. That index takes time to build, so the program prepares it at startup and refreshes it after edits.

Merge sort and quicksort — Merge sort gives predictable O(n log n) time but needs a temporary buffer. Quicksort partitions around a pivot and is efficient on many inputs, although poor partitions can make it slower. Both functions are implemented in the project.

Heapsort and grouping — Heapsort provides an O(n log n) comparison with merge sort and quicksort. The project uses C++ make_heap and sort_heap for this method. Statistics scan the records and use maps to collect counts and balances by group.

### 3.2 Pseudocode

Each position in A points to a customer row. Key(p) returns that row’s customer ID. The search routines return the row position or NONE.

```text
LinearSearch(rows, target)
    FOR each position p in rows
        IF rows[p].ID = target THEN RETURN p
    RETURN NONE
```

```text
BinarySearch(A, target)
    low ← 0
    high ← length(A)
    WHILE low < high
        mid ← floor((low + high) / 2)
        IF Key(A[mid]) = target THEN RETURN A[mid]
        IF Key(A[mid]) < target THEN low ← mid + 1
        ELSE high ← mid
    RETURN NONE
```

```text
MergeSort(A)
    IF length(A) < 2 THEN RETURN A
    L ← MergeSort(first half of A)
    R ← MergeSort(second half of A)
    result ← empty list
    WHILE both lists contain positions
        Move the front position with the smaller key to result
    Append remaining positions to result
    RETURN result
```

```text
QuickSort(A, first, last)
    WHILE first < last
        i ← first
        j ← last
        pivot ← Key(A[floor((first + last) / 2)])
        WHILE i ≤ j
            WHILE Key(A[i]) < pivot DO i ← i + 1
            WHILE Key(A[j]) > pivot DO j ← j - 1
            IF i ≤ j
                Swap A[i] and A[j]
                i ← i + 1
                j ← j - 1
        IF j - first < last - i
            QuickSort(A, first, j)
            first ← i
        ELSE
            QuickSort(A, i, last)
            last ← j
```

```text
HeapSort(A)
    Build a max heap of positions ordered by Key
    FOR end from length(A) - 1 down to 1
        Swap A[0] and A[end]
        Restore the heap by sifting the root down in A[0..end-1]
```

### 3.3 Program flow

The program loads the customer records and prepares a sorted search index before showing the menu. Each choice runs its operation and returns to the menu. Successful edits are saved before the active records are replaced.

## 4. Time Complexity Analysis

Let n be the number of customers and g the number of groups. IDs have bounded length in this dataset, so comparisons are treated as constant-time operations.

Linear search examines one record at a time. Finding the first record takes O(1), while a late or missing ID can require n checks, giving O(n).

Binary search halves the remaining index at every step. After k steps, about n/2^k entries remain, so the lookup takes O(log n). Building its index with merge sort costs O(n log n).

Merge sort has about log n levels and combines n entries across each level. Its recurrence is T(n) = 2T(n/2) + O(n), giving O(n log n) and O(n) extra buffer space.

Quicksort partitions each range in linear time. Balanced partitions give O(n log n). Repeatedly uneven partitions can give O(n²).

Heapsort builds a heap in O(n), then performs n removals that each take up to O(log n), giving O(n log n).

A full add, delete, or update includes copying the records, rebuilding the search index, and writing the file. The index rebuild makes the complete operation O(n log n), even though assigning a single field is O(1).

Filtering one group takes O(n). Map-based counts take O(n log(g + 1)). The location overview also sorts g location names, adding O(g log g).

| Algorithm | Best Case | Average Case | Worst Case |
|---|---|---|---|
| Linear lookup | O(1) | O(n) | O(n) |
| Binary lookup (index ready) | O(1) | O(log n) | O(log n) |
| Merge sort | O(n log n) | O(n log n) | O(n log n) |
| Quicksort | O(n log n) | O(n log n) | O(n²) |
| Heapsort (unique IDs) | O(n log n) | O(n log n) | O(n log n) |
| Complete record edit | O(n log n) | O(n log n) | O(n log n) |
| Filter / average one group | O(n) | O(n) | O(n) |

## 5. Experimental Setup and Results

### 5.1 Timing Methodology

The application measures algorithm calls using std::chrono::steady_clock and displays milliseconds. For this report, an additional benchmark reused the same functions with the first 100, 500, 1,000, 5,000, and 10,000 customers. Each sorting method received the same shuffled index, using seed 42. File reading, index copying, screen output, and result verification were outside the timed section.

Each configuration had one discarded warm-up and three recorded trials. Search trials used an absent ID, ZZZZ999999, so linear search scanned the full subset. Each search trial contained 1,000 lookups, and elapsed time was divided by 1,000. The binary search index was built before timing. These are additional assistant-run measurements from a Linux environment with GCC and -O2, about 9.7 GiB of visible memory, and CPU model unavailable. They are separate from the Windows Visual Studio demonstration.

### 5.2 Results Table

| Size / method | Run 1 / Run 2 (ms) | Run 3 (ms) | Mean (ms) |
|---|---|---|---|
| 5000 / Merge | 0.624264 / 0.760934 | 0.618306 | 0.667835 |
| 5000 / Quick | 0.796046 / 0.631855 | 0.630774 | 0.686225 |
| 5000 / Heap | 0.745402 / 0.812961 | 0.833111 | 0.797158 |
| 5000 / Linear | 0.003013 / 0.003369 | 0.002883 | 0.003089 |
| 5000 / Binary | 0.000049 / 0.000049 | 0.000049 | 0.000049 |
| 10000 / Merge | 1.495420 / 1.462572 | 1.656817 | 1.538270 |
| 10000 / Quick | 1.666020 / 1.500438 | 1.462493 | 1.542984 |
| 10000 / Heap | 1.832274 / 1.871902 | 1.730034 | 1.811403 |
| 10000 / Linear | 0.005953 / 0.005997 | 0.006066 | 0.006005 |
| 10000 / Binary | 0.000053 / 0.000053 | 0.000077 | 0.000061 |

### 5.3 Interpretation: Theory vs. Practice

The results show the expected difference between the search methods. From 100 to 10,000 customers, linear search grew from 0.000034 ms to 0.006005 ms per lookup. Binary search grew from 0.000028 ms to 0.000061 ms. Its time increased much more slowly because each step removes half of the remaining candidates.

All three sorts became slower as the dataset grew. At 10,000 customers, merge sort and quicksort were close at about 1.54 ms, while heapsort took about 1.81 ms. The increase was larger than a simple n log n estimate alone would suggest, so these small measurements do not prove an exact growth curve.

Cache behavior, indirect access through the position index, compiler optimization, and shared-machine activity can affect the timings. Small searches are especially sensitive to measurement overhead. Binary search was the better choice for repeated lookups in this test, while the extra cost of building its index still matters when records change.

## 6. Design Decisions and Discussion

### 6.1 Challenges Encountered

Repeated customer records — The source contained multiple transactions for some customers. We selected the latest row with a valid balance for each customer, then removed the transaction columns. This assumes one account per customer in the working dataset.

Input and file handling — Some locations contained commas, so the loader needed to handle quoted fields. Duplicate IDs and missing customers also needed clear messages. The program writes a temporary file before replacing the active dataset.

### 6.2 Keeping the index and comparisons reliable

Deleting a row shifts every later position. A stale index could point binary search to the wrong customer. The program edits a copy, rebuilds its sorted index and saves the file before switching to the new records and index. This uses extra memory during an edit.

The first sort would give the next algorithm already sorted input if all three shared one list. The program copies a single shuffled list three times, times each algorithm separately and checks that the three results agree.

### 6.3 Limitations

The program loads all records into memory and rewrites the dataset after each edit. Copying records and rebuilding the search index can make frequent edits slow.

Dates of birth are kept as text, and validation is limited. Some gender and location fields are blank. Account ownership, authentication, and concurrent editing would need more work for real banking use.

Heapsort uses standard-library functions. The report benchmark covers up to 10,000 customers, while the application was also exercised with the full dataset.

## 7. Reflection and Lessons Learned

### 7.1 What Worked Well

The program loaded the full dataset and returned the same customer through both search methods. Gender counts matched the expected totals. Using customer ID throughout the menu also made adding, deleting, and updating easier to follow.

### 7.2 What You Would Do Differently

I would separate the source into smaller files and improve date validation. I would also avoid rewriting the full file for every edit and test performance on more input sizes. Repeating the benchmark in Visual Studio would give results closer to the demonstration computer.

## 8. Generative AI Usage Disclosure

Did your team use Generative AI tools? Yes

AI assistance was used in the dataset preparation, implementation, explanation, testing, and report drafting.

Tool used: ChatGPT

Purpose: ChatGPT generated and revised substantial C++ code, prepared the cleaned dataset, added comments, explained algorithms, and drafted this report. It also ran the additional benchmark reported here.

Verification and changes: Kamil ran the program in Visual Studio, checked searches and statistics, and requested changes to the columns, menu, saving behavior, and output. Assistant-run checks covered duplicate IDs, invalid balances, missing customers, save/reload behavior, and agreement between sorting results.

## 9. Repository

[Browse the project files](../README.md) · [Read the C++ implementation](../main.cpp)

The public review package was prepared after grading. It does not establish earlier publication or commit history.
