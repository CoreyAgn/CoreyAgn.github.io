---
layout: default
title: Corey Agnew
---

## Original Artifact

The artifact I selected is from IT-145, an animal rescue software used by the fictional company Grazioso to manage various rescue animals (dogs and monkeys) and to reserve them. 
This program was written in Java and created in August of 2024

[Original Source Code](https://github.com/CoreyAgn/CoreyAgn.github.io/tree/main/artifacts/original)

## Code Review

The following video is my initial code review with planned enhancements

<div style="width: 100%; aspect-ratio: 16 / 9;">
  <iframe
    src="https://www.youtube.com/embed/0OBrxqt8f5k"
    title="CS 499 Code Review"
    style="width: 100%; height: 100%; border: 0;"
    allowfullscreen>
  </iframe>
</div>

## Final Enhanced Artifact
All three enhancements build upon the same original artifact and have been integrated into a single application. The complete program linked below showcases the combined improvements in software design and engineering, algorithms and data structures, and databases.

[Complete Program](https://github.com/CoreyAgn/CoreyAgn.github.io/tree/main/artifacts/FinalProject)

## Software Engineering and Design Enhancement

### Enhancements and Demonstrated Skills
This enhancement allows me to highlight my growth in software development from an earlier project and to address functionality that severely limited the original project. While the transition from Java to C++ is not a direct advantage, it demonstrates my ability to use multiple languages and leverage language-specific features. 

In addition to the language change, I highlighted my skills by refactoring most of the repeated code to improve readability and modularity. My abilities are also shown in how I use C++'s `const` to prevent functions from modifying data passed by reference; I also use `&` when needed to pass by reference rather than create a copy. 

I also added functionality such as unreserving an animal and reserving a specific animal by name. Finally, I implemented basic input validation to restrict input lengths and enforce input data types, preventing numeric overflows and excessively long string inputs. The function that determines equality between strings runs in O(n) time as well, so a hard limit on string length also constrains the runtime.

This program also features extensive exception catching to ensure database connection, CRUD operation completeness, and maintaining the input stream stays open.

### Reflection and Challenges
While going through the process of transitioning to C++, I learned that it is easy to encounter scope creep and create an ever-growing list of what to add and what needs to be done, but by focusing on the scope of the enhancement from Module One, I was able to ground myself and prevent this endless list. 
I also learned the importance of helper functions, such as `equalIgnoreCase`, which determines whether strings are equal regardless of capitalization, since C++ does not have a built-in method for this. 

The only real challenge I ran into during this enhancement was that I unfortunately got a new computer and did not have the requirements file from the initial artifact, which meant I had to take some liberties when assuming functionality.

### Course Outcomes
Overall, I met the planned course outcomes with the software design and engineering enhancement. I led this enhancement with a focus on both security and modularity, while adding functionality. This directly correlates to the course outcome regarding the focus on the security mindset to prevent exploits and mitigate design flaws. 

I also demonstrated my ability to apply well-founded techniques and skills to deliver value through language transitions and functional changes.


## Algorithms and data structure

### Enhancements and Demonstrated Skills

This artifact was chosen to showcase my skills and abilities in algorithms and data structures. I used the same artifact as in Software Engineering and Design because there was no testing or user authentication. 

This enhancement allowed me to showcase my ability to think ahead and use tests to ensure future updates do not break functionality. Using Google Tests, I built a testing suite to validate my database functionality and standard tests for normalized registration and login. 

I also used the Windows operating system and bcrypt headers to implement SHA-256 hashing(no salt) for User passwords as a form of authentication. Throughout the project, I also focused on strategies to keep runtime costs low, ensuring nothing costs more than O(n), except for MongoDB lookups. This is present in the equalIgnoreCase() function, which only compares strings that are length-limited by my other functions. 

Through these changes and performance considerations, this enhancment improved the program by expanding functionality and paving the way for the database connection.

### Reflection and Challenges
While this enhancement was not as demanding in terms of code, it took a significant amount of time to research the specific hashing algorithm and library I wanted to use. While I have used documentation before, Windows documentation was not the best at giving clear definitions for its function arguments, so it required additional research into proper typing. 

This was both a learning opportunity and a challenge as I went through different libraries and documentation. Overall, through my other projects, the libraries and dependencies have been mostly known, so doing it all independently has really highlighted the other half of development that gets overlooked.


### Course Outcomes
Overall, I believe I met the course outcomes I planned for this enhancement. I demonstrated my ability to apply algorithmic principles and standard practices to arrive at the solution: a hashed password.  

Using the windows.h and bcrypt.h headers has also highlighted this, as it is common practice to use existing libraries or open-source projects to avoid rewriting everything. Using the Windows header has also led to a trade-off: the program is now forced to run on Windows, but with most home and work personal computers running Windows, I felt it was worth the trade-off to eliminate the need for installed dependencies. 

This also meets the security outcome by hashing passwords with SHA-256 and implementing password requirements; I chose a minimum length of 8 characters with a special character. 