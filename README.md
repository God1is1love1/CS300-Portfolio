# CS300-Portfolio
## What was the problem you were solving in the projects for this course?
In this course I worked on an advising tool for the Computer Science department at ABC University. Advisors needed a way to load course information from a file, view a complete list of courses in alphanumeric order, and look up any individual course along with its title and prerequisites. The goal was to choose and implement a data structure that could support these tasks efficiently.

## How did you approach the problem? Consider why data structures are important to understand.
I approached the problem by first designing solutions with three different data structures (vector, hash
table, and binary search tree) using pseudocode. This helped me compare how each structure handles loading data, searching, and sorting. Data structures are important because the same problem can have very different performance and complexity depending on which structure you choose. Understanding those trade-offs lets you pick the best tool for the job instead of forcing one structure to do everything.

## How did you overcome any roadblocks you encountered while going through the activities or project?
One recurring issue was file loading. Early on, the program could not find the CSV files at runtime. I solved this by carefully placing the files in the correct working directory and using relative paths. Another challenge was correctly handling the different removal cases in a binary search tree and making sure prerequisites displayed with both course numbers and titles. Breaking the problem into smaller functions and testing each piece (load, search, print, remove) one at a time helped me find and fix these issues.

## How has your work on this project expanded your approach to designing software and developing programs?
Before this course I mostly thought about "making the code work." Now I start by considering how the data will be stored and accessed. Choosing a binary search tree for the final project meant the sorted course list came for free with an in-order traversal, and individual lookups stayed efficient. This experience showed me that good design decisions early on make the rest of the program simpler and more efficient.

## How has your work on this project evolved the way you write programs that are maintainable, readable, and adaptable?
I now write smaller, focused functions instead of putting everything in one place. I also add clear comments and use consistent naming so the code is easier to understand later. Because the course loading, searching, and printing logic are separated, it would be straightforward to change the data structure or add new features without rewriting the entire program. This approach makes the code more maintainable and easier to adapt in the future.
