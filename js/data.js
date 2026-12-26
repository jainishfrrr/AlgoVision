'use strict';
// Text shown in the UI. Pseudocode line numbers match the `line` field sent by C++.
window.AV = window.AV || {};
AV.categories = { sorting: 'Sorting', searching: 'Searching', graph: 'Graph' };

const algo = (id, name, category, info) => ({ id, name, category, ...info });
const lines = (text) => text.split('|');

AV.algorithms = [
  algo('bubble', 'Bubble Sort', 'sorting', {
    summary: 'Swaps neighbouring values until the largest ones bubble to the end.',
    how: 'Each pass walks the array and swaps any neighbouring pair that is in the wrong order. After a pass, the largest remaining value is in its final place.',
    steps: ['Compare the first two values.', 'Swap them if the left one is bigger.', 'Move one place right and repeat.', 'Stop when a full pass makes no swaps.'],
    best: 'O(n)', average: 'O(n²)', worst: 'O(n²)', space: 'O(1)',
    uses: ['Teaching the idea of sorting', 'Checking that nearly sorted data is in order'],
    code: lines('for end from n-1 down to 1:|  for j from 0 to end-1:|    if a[j] > a[j+1]:|      swap a[j], a[j+1]|  if no swaps in this pass: stop') }),
  algo('selection', 'Selection Sort', 'sorting', {
    summary: 'Picks the smallest remaining value and puts it next in line.',
    how: 'The array is split into a sorted left part and an unsorted right part. Each round finds the minimum of the right part and moves it to the boundary.',
    steps: ['Assume the first unsorted value is the smallest.', 'Scan the rest and remember any smaller value.', 'Swap the smallest into the first unsorted position.', 'Move the boundary right and repeat.'],
    best: 'O(n²)', average: 'O(n²)', worst: 'O(n²)', space: 'O(1)',
    uses: ['When writing to memory is expensive, since it swaps at most n-1 times', 'Very small arrays'],
    code: lines('for i from 0 to n-1:|  min = i|  for j from i+1 to n-1:|    if a[j] < a[min]: min = j|  swap a[i], a[min]') }),
  algo('insertion', 'Insertion Sort', 'sorting', {
    summary: 'Slides each new value back into a growing sorted section.',
    how: 'Like sorting playing cards in your hand: take the next value and move it left until the value before it is not bigger.',
    steps: ['Treat the first value as sorted.', 'Take the next value.', 'Swap it left while its neighbour is bigger.', 'Repeat for every value.'],
    best: 'O(n)', average: 'O(n²)', worst: 'O(n²)', space: 'O(1)',
    uses: ['Small or nearly sorted data', 'Data that arrives one item at a time', 'The base case inside faster hybrid sorts'],
    code: lines('for i from 1 to n-1:|  j = i|  while j > 0 and a[j-1] > a[j]:|    swap a[j-1], a[j];  j = j - 1') }),
  algo('merge', 'Merge Sort', 'sorting', {
    summary: 'Splits the array in half, sorts each half, then merges them.',
    how: 'Divide and conquer. Single values are already sorted, and two sorted runs can be merged by repeatedly taking the smaller front value.',
    steps: ['Split the range in two.', 'Sort each half the same way.', 'Compare the front of each half.', 'Write the smaller one back and continue.'],
    best: 'O(n log n)', average: 'O(n log n)', worst: 'O(n log n)', space: 'O(n)',
    uses: ['Stable sorting of records', 'Sorting linked lists', 'External sorting of files too big for memory'],
    code: lines('mergeSort(lo, hi):|  if fewer than 2 items: return|  mergeSort both halves|  compare the fronts of the two halves|  write the smaller value back') }),
  algo('quick', 'Quick Sort', 'sorting', {
    summary: 'Partitions values around a pivot, then sorts each side.',
    how: 'A pivot is chosen (here, the middle value). Smaller or equal values move to its left, larger ones to its right, which puts the pivot in its final place.',
    steps: ['Move the middle value to the end as the pivot.', 'Sweep the range, collecting small values on the left.', 'Put the pivot just after them.', 'Sort the left and right sides.'],
    best: 'O(n log n)', average: 'O(n log n)', worst: 'O(n²)', space: 'O(log n) average, O(n) worst',
    uses: ['General purpose in-memory sorting', 'Part of introsort, used by C++ std::sort', 'Finding the k-th smallest value (quickselect)'],
    code: lines('quickSort(lo, hi):|  move the middle pivot to hi;  i = lo|  for j from lo to hi-1:|    if a[j] <= pivot:|      swap a[i], a[j];  i = i + 1|  swap a[i], a[hi]  (pivot is final)|  quickSort both sides') }),
  algo('heap', 'Heap Sort', 'sorting', {
    summary: 'Builds a max-heap, then repeatedly removes the largest value.',
    how: 'The array is read as a binary tree where every parent is at least as large as its children. The root is the maximum, so it is swapped to the end and the heap repaired.',
    steps: ['Arrange the array into a max-heap.', 'Swap the root with the last heap item.', 'Shrink the heap by one.', 'Sift the new root down, then repeat.'],
    best: 'O(n log n)', average: 'O(n log n)', worst: 'O(n log n)', space: 'O(1)',
    note: 'The O(n log n) best case assumes distinct values. If all values are equal it runs in O(n).',
    uses: ['Guaranteed speed with little memory', 'Priority queues use the same heap', 'Fallback inside introsort'],
    code: lines('build a max-heap|for end from n-1 down to 1:|  swap a[0], a[end]|  a[end] is now final|  siftDown the root within a[0..end):|    swap with the larger child while it is bigger') }),
  algo('linear', 'Linear Search', 'searching', {
    summary: 'Checks values one by one until the target appears.',
    how: 'Start at the first position and compare each value with the target. It works on any array, sorted or not.',
    steps: ['Look at the first value.', 'If it matches, stop.', 'Otherwise move right.', 'Reaching the end means it is absent.'],
    best: 'O(1)', average: 'O(n)', worst: 'O(n)', space: 'O(1)',
    uses: ['Unsorted or small lists', 'Searching linked lists or streams'],
    code: lines('for i from 0 to n-1:|  if a[i] == target:|    return i|return not found') }),
  algo('binary', 'Binary Search', 'searching', {
    summary: 'Halves a sorted range until it finds the target.',
    how: 'Compare the middle value with the target and discard the half that cannot contain it. The array must be sorted, so custom input is sorted first.',
    steps: ['Set low and high to the ends.', 'Check the middle value.', 'Keep the half that could hold the target.', 'Repeat until found or the range is empty.'],
    best: 'O(1)', average: 'O(log n)', worst: 'O(log n)', space: 'O(1)',
    uses: ['Database and dictionary lookups', 'Finding the first bad version (git bisect)', 'Searching for an answer in optimisation problems'],
    code: lines('low = 0, high = n-1|while low <= high:|  mid = low + (high - low) / 2|  if a[mid] == target: return mid|  if a[mid] < target: low = mid + 1|  else: high = mid - 1|return not found') }),
  algo('bfs', 'Breadth First Search', 'graph', {
    summary: 'Explores the grid in rings and finds the fewest-step path.',
    how: 'A queue serves cells in the order they were discovered, so every cell at distance d is visited before any at distance d+1. It ignores weights.',
    steps: ['Put the start in a queue.', 'Take the oldest cell.', 'Add its unseen neighbours.', 'Stop at the destination and trace parents back.'],
    best: 'O(1)', average: 'O(V + E)', worst: 'O(V + E)', space: 'O(V)',
    uses: ['Shortest path in unweighted graphs', 'Friend-of-friend suggestions', 'Web crawling'],
    code: lines('queue = [start]|while queue is not empty:|  node = dequeue;  visit it|  if node is goal: rebuild the path|  for each unseen neighbour:|    set parent, mark seen, enqueue') }),
  algo('dfs', 'Depth First Search', 'graph', {
    summary: 'Follows one route as far as possible before backtracking.',
    how: 'A stack serves the newest discovery first. It finds a path if one exists, but usually not the shortest.',
    steps: ['Push the start on a stack.', 'Pop the newest cell.', 'Push its unvisited neighbours.', 'Backtrack automatically at dead ends.'],
    best: 'O(1)', average: 'O(V + E)', worst: 'O(V + E)', space: 'O(V + E)',
    uses: ['Cycle detection', 'Topological sorting', 'Maze generation and puzzles'],
    code: lines('stack = [start]|while stack is not empty:|  node = pop;  skip if already visited|  mark and visit node|  if node is goal: rebuild the path|  for each unvisited neighbour:|    push it') }),
  algo('dijkstra', "Dijkstra's Shortest Path", 'graph', {
    summary: 'Always expands the cheapest known cell, respecting weights.',
    how: 'A priority queue orders cells by cost from the start. With no negative weights, a cell taken from the queue already has its cheapest cost.',
    steps: ['Give the start a cost of 0.', 'Take the cheapest cell.', 'Offer each neighbour a cost through it.', 'Keep improvements and repeat until the goal.'],
    best: 'O(1)', average: 'O((V + E) log V)', worst: 'O((V + E) log V)', space: 'O(V + E)',
    uses: ['Road navigation', 'Network routing (OSPF)', 'Cheapest-route problems'],
    code: lines('cost[start] = 0|while the priority queue is not empty:|  node = cheapest entry;  visit it|  if node is goal: rebuild the path|  for each neighbour:|    new = cost[node] + weight|    if new is cheaper: update and enqueue') }),
  algo('astar', 'A* Search', 'graph', {
    summary: 'Dijkstra guided toward the goal by a distance estimate.',
    how: 'Cells are ordered by cost so far plus the Manhattan distance to the goal. That estimate never overshoots on a 4-direction grid, so the path stays optimal.',
    steps: ['Give the start a cost of 0.', 'Take the lowest cost + estimate.', 'Update cheaper neighbours.', 'Stop at the goal and trace back.'],
    best: 'O(d)', average: 'Depends on the heuristic', worst: 'O((V + E) log V)', space: 'O(V + E)',
    note: 'd is the path length: with a helpful estimate and no obstacles, only cells near the path are expanded.',
    uses: ['Game character movement', 'Robot path planning', 'Map route finding'],
    code: lines('cost[start] = 0|while the priority queue is not empty:|  node = lowest cost + estimate;  visit it|  if node is goal: rebuild the path|  for each neighbour:|    new = cost[node] + weight|    if new is cheaper: update and enqueue') }),
];
AV.find = (id) => AV.algorithms.find((a) => a.id === id);
