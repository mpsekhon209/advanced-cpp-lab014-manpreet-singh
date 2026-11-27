# Set Analysis Laboratory

## Core goal
Students must implement a set abstraction over integer values and reason carefully about correctness and complexity.

## Required operations
Students should implement and analyze:

- `insert(value)`
- `contains(value)`
- `erase(value)`
- `clear()`
- `size()`
- `empty()`
- `toVector()`
- `equals(other)`
- `isSubsetOf(other)`
- `unionWith(other)`
- `intersectionWith(other)`
- `difference(other)`

## Analysis expectations
This implementation stores unique integers in an unsorted `std::vector`. It is
compact and cache-friendly, but membership checks require a linear scan.

| Operation | Complexity | Reason |
| --- | --- | --- |
| `empty`, `size` | O(1) | Read the vector's size. |
| `contains` | O(n) | Linear search through the elements. |
| `insert` | O(n) | Search to prevent duplicates, then append. |
| `erase` | O(n) | Search and shift later vector elements. |
| `clear` | O(n) | Remove all stored elements. |
| `toVector` | O(n log n) | Copy the elements and sort the copy. |
| `equals`, `isSubsetOf` | O(n log n + m log m) | Sort both sets, then compare or scan. |
| `unionWith`, `intersectionWith`, `difference` | O(n log n + m log m) | Sort both sets, then use a linear set algorithm. |

Here, `n` and `m` are the sizes of the two sets. Sorting and set operations use
O(n + m) temporary/result storage. A returned sorted vector uses O(n) storage.
`insert` is O(n) even when vector append is amortized O(1), because duplicate
prevention first scans the current elements.

Preventing duplicates is essential: a set represents membership, so inserting
an existing value must not change its size or make the value occur more than
once. A multiset, in contrast, stores and counts repeated values. Returning a
sorted vector costs O(n log n); the vector-backed representation itself does
not maintain sorted order, so sorting is needed to provide consistent output.

For small collections, a vector has low overhead and good cache locality. A
hash-based set typically offers O(1) average membership, insertion, and
deletion, but does not guarantee element order and can degrade to O(n) in the
worst case. A balanced-tree set guarantees O(log n) lookup and updates and
keeps elements ordered, at the cost of extra per-node memory and pointer
traversal.

Prefer a set over a vector or list when uniqueness and membership checks are
central. Prefer a vector or list when duplicates or positional order matter.
For large sets requiring fast membership, hashing is often suitable; use a
balanced tree when ordered traversal and predictable logarithmic operations are
more important.

The set operations sort copies before using standard set-algorithm merges.
This avoids repeated linear membership scans while preserving each `Set`
object's contents and returning unique results.
