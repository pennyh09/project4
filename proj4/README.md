# Project X README

Student 1: Kristina Abdullina (924726033)

Student 2: Partner2 Name (123456987)

## Project Status
TThe graph, mutable grid graph, circuit trace, and circuit net implementations were transferred from our Project 3 submission. The map implementation from Project 2 was reused for the CircuitNetlist. The Makefile was updated to support eight GoogleTest executables, three circuit board applications, HTML code coverage, and the removal of generated build files.

## Known Issues
The project fails to function properly in ...

## Code References
* [Different ways to initialize variables](https://stackoverflow.com/questions/22543875/different-ways-to-initialize-variables)
* [Some other link](https://stackoverflow.com)

## Generative AI Use
used to assist with transferring previous project file.

### Prompt 1
How do I iterate over all characters in a string in C++17?

### Response 1
In C++17, you can iterate over all characters in a string using a range-based for loop. Here's an example:
```cpp
#include <iostream>
#include <string>

int main() {
    std::string myString = "Hello, World!";

    // Using range-based for loop to iterate over characters in the string
    for (char c : myString) {
        std::cout << c << " ";
    }

    return 0;
}
```
In this example, the `for (char c : myString)` loop iterates over each character in the string `myString`, and the variable `c` takes on the value of each character in turn. The loop body prints each character followed by a space.

This is a concise and readable way to iterate over the characters in a string in C++17.

### Chagnes 1
I only needed the `for` loop part, and my string was named `bar` so I changed it to just:
```cpp
// AI Generated
for (char c : bar) {
```

### Prompt 2
I need help with transferring my code to Github for my partner

### Response 2
git pull --rebase
git push
This will save your progress and allow your partner to access the transferred files.

### Changes 2
I updated the Github so my partner is able to access the code

### Prompt 3
I have a terminal error zsh: command not found: all: in my makefile how do I fix it

### Response 3
The terminal error:
zsh: command not found: all:
happened because you entered a Makefile rule into the terminal instead of editing the Makefile itself. Nothing was damaged.
 Fix the all rule
1. Click anywhere inside your Makefile editor.
2. Press Command + F.
3. Search for:
all: directories test coverage
4. Replace that line inside the Makefile with:
all: directories test coverage apps