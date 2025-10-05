Github Link: https://github.com/Rama-Vaibhav/DSAPS-ASSIGNMENT2
-----

# Assignment 2 Code Explanation

This document provides a description of the approach, data structures, and algorithms used in the three provided C++ files.

-----

## Question 1: Randomized Queue (`2025201067_A2_Q1.cpp`)

This program implements a randomized queue, which allows for adding elements and removing or sampling a random element.

### Description of Approach

  * **Data Structures**:

      * A custom `deque` class is implemented. It uses a doubly-linked list (`struct LN`) to connect elements sequentially, with `start` and `end` pointers.
      * To allow for O(1) indexed access, the `deque` also maintains a dynamic array of pointers (`LN** arr`). Each element in this array points to a corresponding node in the linked list. This array is managed as a circular buffer using `front_idx`.
      * A `randomized_queue` class is implemented, which contains an instance of the custom `deque` to store its elements.

  * **Algorithms**:

      * `enqueue(T x)`: This function calls the `push_back` method of the internal deque, adding the new element to the end.
      * `dequeue()`: To remove a random element in constant amortized time, the following steps are performed:
        1.  A random `index` is generated within the bounds of the current queue size.
        2.  The value at the random `index` is swapped with the value at the last position (`size() - 1`) in the deque's internal array.
        3.  The `pop_back` method of the deque is called to remove the last element.
      * `sample()`: This function generates a random `index` and returns the element at that position using the deque's indexed access method `D(index)`.

### Compilation and Execution

1.  **Compile the code**:

    ```bash
    g++ 2025201067_A2_Q1.cpp
    ```

2.  **Run the executable**:

    ```bash
    ./a.out
    ```

3.  **Interact with the program**: The program provides a command-line menu to choose between enqueue, dequeue, sample, and exit operations.

-----

## Question 2: Sales Rewards (`2025201067_A2_Q2.cpp`)

This program calculates a "rewards" score based on daily sales data. The score is incremented on days where the sales meet a threshold determined by a running median and a sliding window median.

### Description of Approach

  * **Data Structures**:

      * The code first defines a custom `vector` class to serve as the underlying container for heaps.
      * It then implements `MinPriorityQueue` and `MaxPriorityQueue` to handle integers, as well as `MinPriorityQueue_pair` and `MaxPriorityQueue_Pair` to handle a `Pair` struct (`{int value, int index}`). These are all implemented using the custom vector.

  * **Algorithms**:

      * `running_median`: This function calculates the median of all sales data points seen so far. It uses two heaps: a max-heap (`left`) to store the smaller half of the numbers and a min-heap (`right`) for the larger half. After adding each new number, the heaps are rebalanced to ensure their sizes differ by at most one, allowing for a constant-time median calculation.
      * `sliding_median`: This function calculates the median of the last `d` sales. It also uses a two-heap approach (max-heap `maxH` and min-heap `minH`), but the heaps store `Pair` objects containing both the sales value and its original index. To maintain the sliding window, before calculating the median, `while` loops are used to check the top elements of both heaps. Any element whose index is now outside the current window (`top().index <= i - d`) is removed.
      * The `main` function reads the sales data, calls both median functions to get the required values, and then iterates through the sales from day `d` onwards to check if `sales[i] >= (sliding_median_result + running_median_result)`, incrementing the `rewards` count if the condition is met.

### Compilation and Execution

1.  **Compile the code**:

    ```bash
    g++ 2025201067_A2_Q2.cpp
    ```

2.  **Run the executable**:

    ```bash
    ./a.out
    ```

3.  **Provide Input**: The program will wait for input. First, provide two integers `n` and `d`. Then, on a new line, provide `n` space-separated integers for the daily sales. The final result will be printed to the console.

-----

## Question 3: Optimal Search (`2025201067_A2_Q3.cpp`)

This program solves three different variations of an optimal search problem using dynamic programming. A `type` variable read from input determines which problem to solve.

### Description of Approach

  * **Part 1: Optimal Binary Search Tree (OBST)**

      * **Algorithm**: This part uses dynamic programming to find the minimum cost of a binary search tree. A 2D array `dp[i][j]` stores the minimum cost for a tree built from a sorted sub-array of keys `i` through `j`.
      * **Optimization**: The code uses the Knuth-Yao optimization. It maintains a second array, `optimal_root[i][j]`. When calculating `dp[i][j]`, the search for the optimal root `k` is restricted to the range between `optimal_root[i][j-1]` and `optimal_root[i+1][j]`, which reduces the complexity from O(n³) to O(n²).

  * **Part 2: Basic Robot Costs**

      * **Algorithm**: This part calculates the cost for a simple, fixed search sequence. It iterates from `i = 0` to `n-1`, calculates a cost for each item as `F[i] * (i+1)`, and adds it to a total `sum`.

  * **Part 3: Full Realistic Model**

      * **Algorithm**: This part solves a more complex problem with specific costs for robot movement (`alpha`), scanning (`beta`), and reversing direction (`gamma`). It uses a 3D dynamic programming table `dp[i][j][dir]`. The third dimension, `dir`, tracks the robot's previous direction of movement (left or right) to correctly apply the reversal cost. The code iterates through all possible subproblems `[i, j]` and considers each element `k` within that range as the root. For each `k`, it calculates the total cost by considering two scenarios: searching the left subtree first and then the right, and vice-versa, referencing the `dp` table for the subproblem costs.

### Compilation and Execution

1.  **Compile the code**:

    ```bash
    g++ 2025201067_A2_Q3.cpp
    ```

2.  **Run the executable**:

    ```bash
    ./a.out
    ```

3.  **Provide Input**: The program first expects an integer `type` (1, 2, or 3). The required input that follows depends on this type, as described in the code's logic. The final cost will be printed to the console.