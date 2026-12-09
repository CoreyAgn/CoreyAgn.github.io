---
layout: default
title: Corey Agnew
---

## Professional Self-Assessment
Completing all of my coursework and developing my ePortfolio have demonstrated my abilities to work through problems, stay focused, and learn new skills. Throughout my courses, I have learned to use both relational and non-relational databases, work in 3D space using OpenGL, use logging and testing, implement various data structure and algorithms, and think with a security-first mindset.

While I have not worked in a team environment during my program, I frequently emailed my professors for clarification, took feedback, and implemented it, much like a structured team environment would. I have also taken many writing classes and written reports for varying levels of technical work, such as jargon for software developers, as well as reports that could be shown to non-technical people, such as stakeholders or upper-level management.

Throughout my program, I have had several opportunities to evaluate different data structures and algorithms. One example was in CS 300, where I learned to evaluate runtime and space complexity and the trade-offs among data structures such as vectors, hash tables, and binary search trees. This course helped me understand that while there are several ways to solve a problem, some solutions may be more appropriate, such as an O (n) solution rather than O(n^2).

I have developed several applications throughout my program that demonstrate my software engineering and development skills. For example, I developed a full-stack web application for a fictional travel company, Travlr Getaways, which helped me understand how the front end, back end, and databases interact.

Throughout my program, I have also developed an understanding of the importance of security in software development. In CS 305, I learned to identify vulnerabilities in software dependencies and implement cryptographic solutions. In CS 405, I learned to identify and mitigate vulnerabilities in written C++ code, such as buffer overflows, numeric overflows, and SQL injection. In CS 410, I learned about software reverse engineering, which shaped my perception of documentation and clean code. These courses have helped shape my professional goals and values in software engineering. I want to develop software that is functional, while also being secure, efficient, and maintainable. The skills and mindset I have developed have prepared me to enter the software engineering field, and this ePortfolio provides potential employers with a practical demonstration of those skills.

This project, included in my ePortfolio, has demonstrated my ability to work through problems, implement solutions while evaluating trade-offs, and apply given feedback. This is shown through the three enhancements where I had to rewrite one of my beginner Java classes into C++, decide what data structures and algorithms I would use, such as vectors or an unordered_map, before I implemented databases. The implementation of CRUD operations and MongoDB also highlights my ability to use and transform data. These three enhancements demonstrate my ability to take a relatively simple program designed for one of my early classes and transform it into a more functional, secure, and maintainable piece of software. Together they showcase the range of skills I have developed throughout my computer science program.


## Original Artifact

The artifact I selected is from IT-145, an animal rescue software used by the fictional company Grazioso to manage various rescue animals (dogs and monkeys) and to reserve them. 
This program was written in Java and created in August 2024.

[Original Source Code](https://github.com/CoreyAgn/CoreyAgn.github.io/tree/main/artifacts/original)

## Final Enhanced Artifact
All three enhancements build upon the same original artifact and have been integrated into a single application. The complete program linked below showcases the combined improvements in software design and engineering, algorithms and data structures, and databases.

[Complete Program](https://github.com/CoreyAgn/CoreyAgn.github.io/tree/main/artifacts/FinalProject)

## Code Review

The following video is my initial code review with planned enhancements.

<div style="width: 100%; aspect-ratio: 16 / 9;">
  <iframe
    src="https://www.youtube.com/embed/0OBrxqt8f5k"
    title="CS 499 Code Review"
    style="width: 100%; height: 100%; border: 0;"
    allowfullscreen>
  </iframe>
</div>

## Software Engineering and Design Enhancement

### Enhancements and Demonstrated Skills
This enhancement allows me to highlight my growth in software development from an earlier project and to address functionality that severely limited the original project. While the transition from Java to C++ is not a direct advantage, it demonstrates my ability to use multiple languages and leverage language-specific features. 

In addition to the language change, I highlighted my skills by refactoring most of the repeated code to improve readability and modularity. My abilities are also shown in how I use C++'s `const` to prevent functions from modifying data passed by reference; I also use `&` when needed to pass by reference rather than create a copy. 

I also added functionality such as unreserving an animal and reserving a specific animal by name. Finally, I implemented basic input validation to restrict input lengths and enforce input data types, mitigating numeric overflows and excessively long string inputs. The function that determines equality between strings runs in O(n) time as well, so a hard limit on string length also constrains the runtime.

This program also features extensive exception catching to address database connection issues, failed CRUD operations, and unavailable input streams.

To further improve modularity and maintainability, I separated input validation and animal management into dedicated modules. This reduced the size of the main source file around two-thirds, allowing it to focus primarily on application flow and menu navigation. This separation of responsibilities also makes the individual functions easier to maintain and test.

### Reflection and Challenges
While going through the process of transitioning to C++, I learned that it is easy to encounter scope creep and create an ever-growing list of what to add and what needs to be done, but by focusing on the scope of the enhancement from Module One, I was able to ground myself and prevent this endless list. 
I also learned the importance of helper functions, such as `equalIgnoreCase`, which determines whether strings are equal regardless of capitalization, since C++ does not have a built-in method for this. 

The only real challenge I ran into during this enhancement was that I unfortunately got a new computer and did not have the requirements file from the initial artifact, which meant I had to take some liberties when assuming functionality.

### Course Outcomes
Overall, I met the planned course outcomes with the software design and engineering enhancement. I led this enhancement with a focus on both security and modularity, while adding functionality. This directly correlates to the course outcome regarding the focus on the security mindset to prevent exploits and mitigate design flaws. 

I also demonstrated my ability to apply well-founded techniques and skills to deliver value through language transitions and functional changes.

## Algorithms and Data Structures

### Enhancements and Demonstrated Skills

This artifact was chosen to showcase my skills and abilities in algorithms and data structures. I used the same artifact as in Software Engineering and Design because there was no testing or user authentication. 

Initially, I implemented an `unordered_map` to store user credentials, providing an average lookup time complexity of O (1). This demonstrated my ability to select an appropriate data structure based on performance requirements. During my database enhancement, this implementation was replaced with MongoDB to provide persistent user storage.

This enhancement allowed me to demonstrate my ability to anticipate and use tests to ensure future updates do not break functionality. With my professor's feedback, I used Google Test to build a test suite to validate my database functionality and standard tests for normalized registration and login. 

I also used the Windows operating system and bcrypt headers to implement SHA-256 hashing (without a salt) for user passwords as a form of authentication. Throughout the project, I also focused on strategies to keep runtime costs low, such as O(n) searching for animal reservations and limiting the length of user-provided strings. This is demonstrated by the `equalIgnoreCase()` function, which operates in O(n) time for the length of the strings being compared. 

Through these changes and performance considerations, this enhancement improved the program by expanding functionality and paving the way for the database connection.

### Reflection and Challenges
While this enhancement was not as demanding in terms of code, it took a significant amount of time to research the specific hashing algorithm and library I wanted to use. While I have used documentation before, Windows documentation was not the best at giving clear definitions for its function arguments, so it required additional research into proper typing. 

This was both a learning opportunity and a challenge as I went through different libraries and documentation. Overall, through my other projects, the libraries and dependencies have been mostly known, so doing it all independently has really highlighted the other half of development that gets overlooked.

### Course Outcomes
Overall, I believe I met the course outcomes I planned for this enhancement. I demonstrated my ability to apply algorithmic principles and standard practices to arrive at the solution: a hashed password.  

Using the `windows.h` and `bcrypt.h` headers has also highlighted this, as it is common practice to use existing libraries or open-source projects to avoid rewriting everything. Using the Windows header has also led to a trade-off: the program is now forced to run on Windows, but with most home and work personal computers running Windows, I felt it was worth the trade-off to eliminate the need for additional cryptographic dependencies. 

This also meets the security outcome by hashing passwords with SHA-256 and implementing password requirements; I chose a minimum length of 8 characters with a special character. 

## Databases

### Enhancements and Demonstrated Skills

This enhancement involved replacing the hard-coded animals and users used for testing with Mongocxx, a MongoDB driver for C++. Following feedback, I also defined indexing and schemas for the database to ensure all required fields have values and to allow a new instance of MongoDB to receive them, ensuring consistency. 

I have also demonstrated my ability to perform all CRUD operations while maintaining database integrity. This enhancement also addresses over-querying the database; while the implementation would need to change for an extremely large dataset, as that is not the expectation, I load all animals into vectors and perform lookups on them rather than constantly querying the database. 

Finally, this enhancement demonstrates my ability to understand and use databases and to implement external dependencies. It also shows my ability to work through documentation to reach my solution.

### Reflection and Challenges

This enhancement has proven to be the most challenging among the enhancements. While I have had exposure to MongoDB in the past, the mongocxx driver and its C++ implementation were completely new to me, so I had to learn the specific documentation. Before beginning this enhancement, I had an idea of what I needed to do, but during implementation I learned just how much is actually needed for proper functionality without cutting corners. 

This also posed a challenge: I encountered an issue with the vcpkg package manager while installing the database because it wasn’t recognizing the files. This took several attempts, as my research led me to an endless number of solutions. This both allowed me to learn how to fix issues like this in the future and highlights my methodical and problem-solving strategies. 

### Course Outcomes

I have demonstrated the ability to apply well-founded, innovative techniques to deliver value. I have implemented CRUD functionality (Create, Read, Update, Delete) and integration with MongoDB. I also expanded the database implementation to include both the animals from the original artifact and the users from the DSA enhancement. 
I have also met the outcome regarding designing and evaluating computing solutions while managing trade-offs. This is shown by my choice of MongoDB as a non-relational database, rather than using SQL, allowing me to store different animal types with varying fields while maintaining common properties.

