CS 300 Project Reflection



1. What was the problem you were solving in the projects for this course?

The goal of these projects was to create a program that would help academic advisors at ABC University find and organize course information. The program needed to load course data from a file, display all courses in alphanumeric order, and let users search for individual courses and their prerequisites. In Project One, I largely planned out how the program would work, while Project Two was where I actually put everything together in C++.



2. How did you approach the problem? Consider why data structures are important to understand.

I started by writing pseudocode for a vector, hash table, and binary search tree. I then compared how each one worked and looked at their advantages, disadvantages, and efficiency. I decided to go with the binary search tree because it made the most sense for what the program needed to do, especially when it came to printing courses in order. Before this course, I hadn't put as much thought into how much of a difference the choice of data structure could make. Working through the comparisons helped me understand that there isn't necessarily one best option for every situation.



3. How did you overcome any roadblocks you encountered while going through the activities or project?

I definitely ran into a few problems while working on Project Two. One of the bigger issues was accidentally putting some of my functions inside the binary search tree class when they were supposed to be outside of it. This caused several errors that I had to figure out. I also made a mistake in my prerequisite validation that would have caused the program to reject valid information. I worked through these problems by going back over my code, looking at what was causing the errors, and making changes until things worked correctly. Once I got everything running, I tested loading the CSV file, printing the course list, and searching for specific courses.



4. How has your work on this project expanded your approach to designing software and developing programs?

One thing I took away from these projects is that spending more time planning can make the actual coding process easier. Having the pseudocode from Project One gave me a general idea of what I needed to build in Project Two, rather than starting completely from scratch. It also helped me see how the different parts of a program connect to each other. I think moving forward I'll spend more time considering how I want to organize my code and what data structures would work best before I start writing everything.



5. How has your work on this project evolved the way you write programs that are maintainable, readable, and adaptable?

I think these projects helped me get better at keeping my code organized instead of trying to handle everything in one place. Breaking the program into separate functions for loading data, searching for courses, and printing information made it easier to work on individual parts and figure out where something went wrong. I also got more practice with naming variables clearly, adding comments, and checking for invalid input. These are things I want to continue improving on because they make it much easier to come back to a program later and understand what I was doing.
