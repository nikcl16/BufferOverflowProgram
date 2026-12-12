# BufferOverflowProgram

A console-based application that validates user input to prevent buffer overflow.  The program receives input, checks its validity, and stores its data in a SQLite table.<br>
Made by Nikki Buffington for the CS 499 Computer Science Capstone, Enhancements One and Three, viewable [here](https://nikcl16.github.io/).

## Enhancement One Narrative: Software Design and Engineering

The artifact for Enhancement One, the Buffer Overflow Program, receives user input and validates it to prevent buffer overflow.  The program truncates input larger than 19 bytes, and two Python files are included with example input (one that should fail and one that should succeed).  The C++ program was created in July of 2026 to practice input validation, recognition of variable memory sizes, and the use of null terminators.<br>

It is included in the Computer Science Capstone because of its focus on secure coding and expandability.  Since the original program is simple, there are many ways to expand it.  The artifact demonstrates familiarity with C++ variables—specifically, C-style strings, which use the null terminator.  Since this is the case, where a 20-byte limit is enforced, the program really checks for 19 bytes.  Enhancement One involves expanding the Buffer Overflow Program in terms of security, documentation, and modularity.  Because the program originally didn’t contain loops but does now with the enhancement, cin.ignore() statements were necessary to clear the input stream.  Without them, the leftover text gets used as the next input, causing unexpected behavior.  Additionally, what was initially a single main function is split into multiple functions for better organization and clarity.<br>

With this enhancement, course outcomes #2, #3, and #5 are met.  Outcome #2 describes professional-quality communication of the enhancements, which this narrative, along with the Enhancement Two and Three narratives, will accomplish.  Outcome #3 outlines effectively designing a computing solution while managing possible trade-offs, which is achieved by Enhancement One—the added loops and security measures made the main function lengthy, so it was split into multiple parts and documented more precisely to retain readability.  Finally, Outcome #5 emphasizes a security mindset when coding, which was also achieved during this enhancement through thorough input validation and, of course, buffer overflow prevention.<br>

During the process of enhancing and modifying the artifact, I learned about several nuances of C++, like the different functions used for character arrays versus strings.  I also learned about the XML documentation format, which helped me label the components of my code neatly and communicate clearly about what each function and parameter does.

## Enhancement Three Narrative: Databases

Enhancement Three of the Computer Science Capstone involves the Buffer Overflow Program artifact, which originally received user input and validated its contents, preventing buffer overflow by enforcing a maximum byte limit.  It was created for Secure Coding (CS 405) and focused on familiarization with variable memory sizes and their limits.  After Enhancement One improved the same artifact, it gained greater depth and organization through the addition of multiple functions and changes to variables.<br>

The Buffer Overflow Program is an important addition to the ePortfolio for its emphasis on security—namely, input validation.  Furthermore, Enhancement Three demonstrates familiarity with database management and with integrating SQLite with C++ through the added database feature and automatic event recording.  Specifically, it improves the artifact’s reportability by storing input data, error flags, and timestamps in a SQLite table.<br>

With the completion of Enhancement Three, all five course outcomes are achieved.  Enhancements One and Two covered outcomes #2-5, and Enhancement Three, along with this narrative, covers outcomes #1, #2, and #5.  Outcome #1, emphasizing collaborative environments, is accomplished by the enhancement’s involvement in both the security and database management subtopics of computer science.<br>

While creating Enhancement Three, I learned more about how C++ can interact with SQLite and how to create an organized, functional Database class that prevents SQL injection through a prepared-statement function.  While integrating the database component was difficult at first, using the SQLite3 documentation and other online educational articles helped me significantly.
