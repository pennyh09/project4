# Render Board Analysis

## Data

Fill out the remaining parts of the following tables.

| | CPU EPS |
|---|---|
| Instructor | 5671.61 |
| Student | 3745.07 |

| | Scaling |
|---|---|
| I-to-S | 1.51442 |

Scale the instructor numbers with the I-to-S scaling.

| File | I Nets | I Layers | I Net Time (ns) | I Route Time (ns) | I Layers Time (ns) | S Nets | S Layers | S Net Time (ns) | S Route Time (ns) | S Layers Time (ns) |
|---|---|---|---:|---|---|---|---|---|---|---|
| simple.net | 14 | 3 | 242,371 | 16,011,209 | 1,697,097 | 14 | 6 | 158,917 | 97,458 | 15,565,875 |
| countdown.net | 37 | 8 | 1,027,787 | 235,459,795 | 7,478,082 | 37 | 10 | 201,875 | 503,000 | 385,309,875 |
| clock.net | 87 | 13 | 1,381,530 | 1,624,798,878 | 57,401,957 | 87 | 18 | 324,625 | 1,005,583 | 7,025,661,587 |

## Analysis

### Is there deviation in the number of nets or layers from routing? If so, can you explain the deviation?

Our implementation produces the same number of nets as the instructor's implementation for all three files: 14 for simple.net, 37 for countdown.net, and 87 for clock.net. However, our implementation uses more layers. For simple.net, we produce 6 layers instead of 3; for countdown.net, we produce 10 instead of 8; and for clock.net, we produce 18 instead of 13.

We believe this difference is mainly caused by our routing and layer minimization strategies. Our implementation uses a greedy approach that attempts to merge compatible layers without creating shorted nets. It checks whether layers can be combined, but it does not explore every possible routing arrangement to find the minimum number of layers. The order in which layers are created and merged can also affect the final result. Therefore, our implementation produces valid boards but does not minimize the number of layers as effectively as the instructor's implementation.

### How is your netlist performing compared to the instructors? What appears to be the dominant time constraint?

Our netlist construction performs faster than the instructor's CPU-adjusted results for all three files. For simple.net, our implementation takes 158,917 ns compared to the instructor's 242,371 ns. For countdown.net, it takes 201,875 ns compared to 1,027,787 ns. For clock.net, it takes 324,625 ns compared to 1,381,530 ns.

Netlist construction involves processing the input data and creating the corresponding circuit objects, including their nets and pin locations. As the number of nets increases, more information needs to be processed. However, this stage remains relatively efficient in our implementation. The main time constraints within this stage are processing the input and constructing the necessary circuit data structures. Netlist construction is not the dominant constraint in our overall program because it takes significantly less time than layer minimization.

### How is your routing performing compared to the instructors? What appears to be the dominant time constraint?

Our routing stage is significantly faster than the instructor's CPU-adjusted results for all three files. Our implementation takes 97,458 ns for simple.net, 503,000 ns for countdown.net, and 1,005,583 ns for clock.net. The instructor's adjusted routing times are approximately 16,011,209 ns, 235,459,795 ns, and 1,624,798,878 ns, respectively.

One possible explanation is that our initial routing approach performs less optimization than the instructor's. Although our implementation successfully routes the nets, it creates more layers, suggesting that it may prioritize generating a valid initial route rather than finding a more efficient arrangement. The main computational work in this stage involves constructing connections between pins and placing traces. As the number of nets and connections increases, more routing work is required. However, routing is not the dominant performance constraint in our overall implementation because its execution time is much smaller than that of layer minimization.

### How is your layer minimization performing compared to the instructors? What appears to be the dominant time constraint?

Layer minimization is the slowest stage of our implementation and performs significantly slower than the instructor's CPU-adjusted results. For simple.net, our implementation takes 15,565,875 ns compared to the instructor's 1,697,097 ns. For countdown.net, it takes 385,309,875 ns compared to 7,478,082 ns. For clock.net, it takes 7,025,661,587 ns compared to 57,401,957 ns.

The main performance constraint appears to be the geometric collision checking required to determine whether layers can be merged. Our implementation compares nets across layers to detect conflicts involving pins and traces. Trace comparisons can be particularly expensive because traces are expanded into individual edges, which must then be checked for intersections. As the circuit becomes larger, the number of potential comparisons also increases.

To improve performance, we added a compatibility caching system to our layer minimization algorithm. Instead of repeatedly checking whether layers are compatible after every merge, our implementation calculates compatibility between the initial layers and stores the results. When two layers are merged, their compatibility with other layers is updated using the cached information. This avoids repeating many expensive geometric checks.

This optimization reduced the total runtime of countdown.net from approximately 729 ms to 386 ms and clock.net from approximately 12.02 seconds to 7.03 seconds. Our latest simple.net runtime also decreased to approximately 15.82 ms. However, the initial compatibility calculations still require many net and trace comparisons, so layer minimization remains the dominant time constraint, especially for larger circuits.