# C++17 Data Structures & Algorithms Fundamentals

From-scratch C++17 implementations with STL containers and assertion-based checks, built to strengthen C++ and algorithmic fundamentals.

## Files
- `linked_list.cpp` — Singly linked list (`push_front`, `push_back`, `remove_value`, `reverse`, destructor cleanup)
- `stack_queue.cpp` — Templated `Stack<T>` and fixed-capacity `CircularQueue<T>`
- `search_and_sort.cpp` — `linear_search`, `binary_search`, `bubble_sort`, `selection_sort`, and `merge_sort`

## Build & Run
```bash
g++ -std=c++17 -O2 -Wall -Wextra linked_list.cpp -o linked_list && ./linked_list
g++ -std=c++17 -O2 -Wall -Wextra stack_queue.cpp -o stack_queue && ./stack_queue
g++ -std=c++17 -O2 -Wall -Wextra search_and_sort.cpp -o search_and_sort && ./search_and_sort
```
