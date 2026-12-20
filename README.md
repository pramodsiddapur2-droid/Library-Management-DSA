# Library Book Management System Using Hash Table with Separate Chaining

This project is a menu-driven C program that manages books using a hash table
with separate chaining.

## Features

1. Add a book
2. Search for a book
3. Display all books
4. Delete a book
5. Exit

## Data Structures

- `HashTable`: an array of 10 pointers to linked-list nodes
- `BookNode`: stores an integer book ID, a title, and a `next` pointer
- Singly linked lists: resolve collisions in each hash-table bucket
- Dynamic memory: `malloc()` allocates nodes and `free()` releases them

The hash function is:

```text
bucket = bookID % 10
```

## Build

Compile with a C11-compatible compiler:

```text
gcc -std=c11 -Wall -Wextra -pedantic main.c -o library_management
```

On Windows, the source can also be compiled with an installed C compiler to
create `library_management.exe`.

## Run

```text
library_management.exe
```

Enter a menu number from 1 to 5. Book IDs must be non-negative whole numbers.
Titles may contain spaces and must not be blank. The title limit is 255
characters.

## Implementation Notes

- New nodes are inserted at the head of their bucket chain.
- Duplicate IDs are detected before a node is allocated.
- Search and delete operations inspect only the chain in the matching bucket.
- Display operation traverses all 10 buckets and every node in each chain.
- Before exit, `freeHashTable()` frees every node.

## Complexity

Let `n` be the number of stored books:

| Operation | Average Time | Worst Time |
|---|---:|---:|
| Add | O(1) | O(n) |
| Search | O(1) | O(n) |
| Delete | O(1) | O(n) |
| Display all | O(n + 10) | O(n + 10) |

The worst case occurs when all IDs map to the same bucket.

For the full problem statement, algorithms, data structures, and flowcharts,
see [PROJECT_REPORT.md](PROJECT_REPORT.md).
