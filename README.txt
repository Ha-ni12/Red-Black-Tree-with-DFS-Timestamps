Red-Black Tree with DFS Timestamps Implementation

==========================================

Name: [Hani Saleh Ali Saad Al Shalal]
Student Number: [210204906]

==========================================


To compile and run the program, follow these instructions:

1. Step 1: Compile the Code
   Use the following command in the terminal to compile the code:

   g++ main.cpp -o rbtree.exe

2. Step 2: Run the Program
   After the code is compiled, run the program by executing the following command:

   ./rbtree.exe input.txt

   Make sure that the input.txt file is in the same directory as the compiled program (rbtree.exe). This file should contain commands to insert, remove, query, or perform DFS traversal on the Red-Black Tree.

Known Bugs and Limitations:

- Malformed Input Handling: If the input.txt file contains invalid or malformed commands, the program may not behave as expected. Proper input formatting is necessary for correct execution.
- Complexity of Balancing: While the program efficiently maintains the Red-Black Tree properties, in edge cases (e.g., removing a node with a sibling that has a red child), the balancing operations might appear more complex than expected. This does not affect functionality but may cause some minor inefficiencies.
- Root Node Deletion: In some cases, deleting the root node may cause a minor balancing issue, though the tree is eventually rebalanced correctly.
- Limited Query: The query command only supports discovery and finish time queries; other node attributes or values are not queried or displayed.
- Input Validation: Input validation is basic. Any unexpected input might cause the program to behave unpredictably.