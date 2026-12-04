# Project X README

Student 1: Kristina Abdullina (924726033)

Student 2: Penny He (923758739)

## Project Status

The graph, mutable grid graph, circuit trace, and circuit net implementations were transferred from our Project 3 submission. The map implementation from Project 2 was reused for CircuitNetlist. The Makefile was updated to support eight GoogleTest executables, three circuit board applications, HTML code coverage, and the removal of generated build files.

We implemented the CircuitLayer and CircuitBoard functionality, including detecting shorted and broken nets, routing connections, and minimizing circuit board layers. We also implemented compatibility caching to reduce repeated geometric collision checks during layer minimization.

We tested our implementation using simple.net, countdown.net, and clock.net. All three generated boards passed verification without broken or shorted nets. Our latest measured runtimes were 15.82 ms for simple.net, 386.01 ms for countdown.net, and 7.03 seconds for clock.net.

## Known Issues

Our implementation produces valid boards for all three provided examples, but it uses more layers than the instructor's implementation. We produce 6 layers instead of 3 for simple.net, 10 instead of 8 for countdown.net, and 18 instead of 13 for clock.net.

Layer minimization remains our main performance bottleneck. Although simple.net and countdown.net meet the CPU-adjusted instructor-based runtime limits, clock.net still exceeds the instructor-based limit. Our layer minimization uses a greedy merging approach that may not produce the smallest possible number of layers.

## Code References

- Our previous Project 2 and Project 3 implementations.
- ECS 36C Project 4 specification, including its discussion of graph coloring and circuit layer conflicts.
- [Graph Coloring — Wikipedia](https://en.wikipedia.org/wiki/Graph_coloring) (a reference linked in the assignment).
- [deal.II Graph Coloring Documentation](https://dealii.org/9.0.0/doxygen/deal.II/namespaceGraphColoring.html) (related conceptual reference, if reviewed).
- [Boost Dynamic Bitset Documentation](https://www.boost.org/doc/libs/latest/libs/dynamic_bitset/doc/html/dynamic_bitset/index.html) (related conceptual reference, if reviewed).

The external references above describe related concepts. Our implementation does not directly incorporate code from these websites. Retain only references that we actually consulted.

## Generative AI Use

We used ChatGPT (OpenAI) during Project 4 for explanations of circuit layer and board functionality, implementation guidance, debugging, code review, performance optimization, and preparation of ANALYSIS.md and README.md.

ChatGPT provided explanations and hints, as well as code suggestions for collision detection, layer minimization, direct net compatibility checking, and compatibility caching. We incorporated or adapted some of these suggestions and tested the resulting implementation using GoogleTests and board verification.

The following prompt, response, and change records document the AI-assisted work completed during the project.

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

### Prompt 4
I am working on the CircuitLayer implementation. Can you explain how to detect shorted nets and how pin-to-pin, pin-to-trace, and trace-to-trace intersections should be handled? I want to understand the logic before implementing it.

### Response 4
To detect shorted nets, we need to check whether two different nets occupy the same electrical location on a layer.

There are three main cases:

1. Pin-to-pin: Two different nets have pins at the same location.
2. Pin-to-trace: A pin from one net touches a trace belonging to another net.
3. Trace-to-trace: Traces from different nets intersect.

We can compare the pins and traces of each pair of nets. For trace intersections, we can use the `Elaborate()` function to expand traces into individual edges and compare their locations using an intersection-checking helper.

We should verify that the collision-detection logic works correctly before using it to determine whether two circuit layers can be merged.

### Changes 4
We worked on detecting electrical conflicts in `CircuitLayer.cpp` and used the provided tests to check the implementation.

### Prompt 5
Can you help me understand how layer minimization works? I want to know how we can combine two layers while making sure they do not create shorts or broken connections.

### Response 5
Layer minimization attempts to combine layers while preserving valid electrical connections.

A greedy approach can be used:

1. Select a layer.
2. Compare it with the remaining layers.
3. Check whether the nets from both layers are compatible.
4. If the combination is valid, merge the layers.
5. Continue until no further compatible merges are found.

The order of the merges can affect the final result. A greedy algorithm can produce a valid board without necessarily finding the minimum possible number of layers.

ChatGPT also provided implementation guidance and code suggestions for `MinimizeLayers()`.

### Changes 5
We developed the layer-merging logic in `CircuitBoard.cpp` and tested whether the resulting circuit boards contained broken or shorted nets.

### Prompt 6
Our implementation is working, but some of the functions seem to perform repeated calculations. Can you help us identify unnecessary operations and explain how we might improve performance?

### Response 6
The main bottleneck appears to be `MinimizeLayers()`, which repeatedly checks whether layers can be merged.

One possible optimization is to avoid checking the same condition multiple times. For example, if compatibility has already been verified, repeating the shorted-net check on the merged candidate may be unnecessary, provided the existing layers are valid and the compatibility check covers all relevant conflicts.

The relevant code includes:

```cpp
if (!layers[i].CanMergeWith(layers[j])) {
    continue;
}
```

We should preserve correctness by running the tests and verifying the generated boards after changing the validation logic.

### Changes 6
We removed redundant validation from `MinimizeLayers()` and verified the generated boards using `verifyboard`.

### Prompt 7
Can you explain whether comparing two nets directly would be more efficient than creating a temporary circuit layer every time? I want to understand the advantages of this approach.

### Response 7
Currently, `CanMergeWith()` creates a temporary `CCircuitLayer` for every pair of nets:

```cpp
CCircuitLayer temporary;

temporary.AddCircuitNet(netA, false);
temporary.AddCircuitNet(netB, false);

if (temporary.GetShortedNets(shortedNets)) {
    return false;
}
```

This is expensive because `GetShortedNets()` repeatedly expands traces and checks their intersections.

A direct net-to-net compatibility check can avoid temporary layer construction. It still needs to detect pin-to-pin, pin-to-trace, and trace-to-trace conflicts.

ChatGPT proposed and supplied a `NetsConflict()` helper function for this purpose.

### Changes 7
We added the AI-suggested `NetsConflict()` helper to `CircuitLayer.cpp` and updated `CanMergeWith()` to call it directly. We compiled the project and verified the generated boards.

### Prompt 8
How do I find where to insert the new helper function in CircuitLayer.cpp?

### Response 8
Open `src/CircuitLayer.cpp`.

Press Command + F and search for:

```cpp
static bool EdgesIntersect(
```

Scroll to the end of that function, then insert the new helper before:

```cpp
struct CCircuitLayer::SImplementation {
```

The structure should look like:

```cpp
    return sameSquare;
}

// INSERT NetsConflict() HERE

struct CCircuitLayer::SImplementation {
```

Do not delete either existing section.

### Changes 8
We located the appropriate position in `CircuitLayer.cpp` and inserted the helper function.

### Prompt 9
Can you check whether the new collision-detection helper and the updated CanMergeWith() function are correct?

### Response 9
The new helper checks the required collision categories:

- Pin-to-pin conflicts
- Pin-to-trace conflicts in both directions
- Trace-to-trace conflicts using elaborated edges

The updated `CanMergeWith()` calls `NetsConflict()` directly instead of constructing temporary layers.

The code appears structurally correct, but compilation and unit tests are needed to verify its behavior.

Recommended commands:

```bash
make
make test
```

After compilation, verify the generated board:

```bash
./bin/routenetlist -i data/simple.net -o simple.brd
./bin/verifyboard -i simple.brd
```

### Changes 9
We checked the updated implementation, compiled the program, and verified the output boards.

### Prompt 10
Our implementation is still slower than the instructor's benchmark. Can you explain what 100% slower means and how we should compare our results with the instructor's?

### Response 10
100% slower means taking twice as long as the instructor's runtime.

The assignment allows the more lenient of:

1. Twice the instructor's runtime, adjusted for CPU performance.
2. Three standard deviations above the class average.

The instructor's results should be scaled using the CPU benchmark before comparing execution times.

The main performance issue in our implementation is layer minimization, which accounts for almost all of the runtime on the larger example circuits.

### Changes 10
We compared our measurements with the instructor's CPU-adjusted results and focused further optimization efforts on layer minimization.

### Prompt 11
We are still spending most of our runtime checking whether layers can be merged. Can you explain whether caching the results of these compatibility checks could improve performance?

### Response 11
ChatGPT suggested caching which layers are compatible.

Instead of performing the same geometric checks after every merge, we can calculate initial compatibility and store the results in a two-dimensional boolean matrix.

For example:

```cpp
std::size_t count = layers.size();

std::vector<std::vector<bool>> compatible(
    count, std::vector<bool>(count, true));

for (std::size_t i = 0; i < count; i++) {
    for (std::size_t j = i + 1; j < count; j++) {
        bool canMerge = layers[i].CanMergeWith(layers[j]);

        compatible[i][j] = canMerge;
        compatible[j][i] = canMerge;
    }
}
```

When two layers are merged, their compatibility with another layer can be updated using the cached information:

```cpp
bool canMerge =
    compatible[i][k] && compatible[j][k];

compatible[i][k] = canMerge;
compatible[k][i] = canMerge;
```

This works for the current merging approach because merging combines existing nets without changing their trace geometry.

ChatGPT also provided a revised `MinimizeLayers()` implementation using this cache.

### Changes 11
We incorporated the AI-generated compatibility-caching approach into `CircuitBoard.cpp` to avoid repeated geometric comparisons during layer minimization.

### Prompt 12
How can we check whether the new compatibility cache actually improves performance without affecting the correctness of our boards?

### Response 12
We should compile and run the tests before comparing performance.

```bash
make
make test
```

Then run the routing and verification programs:

```bash
./bin/routenetlist -i data/countdown.net -o countdown.brd
./bin/verifyboard -i countdown.brd
```

Compare the updated total runtime against the previous measurement while checking that the net count and layer count remain consistent.

For the other examples, repeat the same process with `simple.net` and `clock.net`.

The goal is to reduce runtime without introducing broken or shorted nets.

### Changes 12
We benchmarked all three provided examples after implementing compatibility caching.

Our latest results were:

- `simple.net`: 15,822,333 ns
- `countdown.net`: 386,014,792 ns
- `clock.net`: 7,026,996,628 ns

All three boards passed verification without broken or shorted nets.

### Prompt 13
How do we save our working implementation in Git before making more changes?

### Response 13
We can check which files have changed using:

```bash
git status --short
```

Stage only the relevant source files:

```bash
git add src/CircuitBoard.cpp src/CircuitLayer.cpp
```

Then create a checkpoint:

```bash
git commit -m "Cache layer compatibility to improve routing performance"
```

This allows us to preserve the working implementation before attempting further changes.

### Changes 13
We created Git checkpoints during development so we could preserve working versions of our implementation.

### Prompt 14
Can you help calculate the CPU scaling factor using the instructor's CPU EPS of 5671.61 and our CPU EPS of 3745.07?

### Response 14
The CPU scaling factor is calculated by dividing the instructor's CPU EPS by our CPU EPS:

```text
I-to-S scaling = 5671.61 / 3745.07
               ≈ 1.51442
```

We multiply the instructor's execution times by this factor to account for the difference in CPU performance.

For example:

```text
Adjusted instructor time =
    Original instructor time × 1.51442
```

This provides a more appropriate comparison between the two systems.

### Changes 14
We calculated the CPU scaling factor and used it to update the instructor timing values in `ANALYSIS.md`.

### Prompt 15
Can you explain why our implementation produces the same number of nets as the instructor's but uses more layers? I also want to understand which part of our implementation is the biggest performance constraint.

### Response 15
Our implementation preserves the expected net counts but uses more layers because the routing and minimization strategies differ from the instructor's.

Our layer minimization uses a greedy approach that combines compatible layers without exploring every possible arrangement. Consequently, the resulting layer count depends on the initial routing and the order of merges.

The largest performance constraint is layer minimization.

The implementation compares nets across layers to detect conflicts involving pins and traces. Trace comparisons can be expensive because traces are expanded into edges and checked for intersections.

Compatibility caching reduces repeated checks, but the initial compatibility calculations still require many geometric comparisons.

### Changes 15
We reviewed the differences between our layer counts and the instructor's results and used the explanations to understand the limitations of our minimization strategy.

### Prompt 16
Can you help us organize our most recent performance measurements into the ANALYSIS.md table and review our explanations for the four analysis questions?

### Response 16
ChatGPT organized our benchmark results using the CPU scaling factor and provided a Markdown table containing the instructor's adjusted timing measurements alongside our latest results.

The explanations covered:

1. Differences in net and layer counts.
2. Netlist construction performance.
3. Initial routing performance.
4. Layer minimization performance.

The analysis identified repeated geometric collision checks as the likely main bottleneck and described the improvements from compatibility caching.

ChatGPT also drafted text for the four analysis responses, which we reviewed for consistency with our implementation and measured results.

### Changes 16
We updated `ANALYSIS.md` with our latest benchmark results and completed the four written analysis questions.