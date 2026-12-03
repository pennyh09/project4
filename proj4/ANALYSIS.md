# Render Board Analysis

## Data
Fill out the remain parts of the following tables.
|            | CPU EPS |
|------------|---------|
| Instructor | 5671.61 |
| Student    |    3745.07     |

|        | Scaling |
|--------|---------|
| I-to-S |  1.5144       |

Scale the instructor numbers with the I-to-S scaling.
| File           | I Nets   | I Layers | I Net Time (ns) | I Route Time (ns) | I Layers Time (ns) | S Nets   | S Layers  | S Net Time (ns) | S Route Time (ns) | S Layers Time (ns) |
|----------------|----------|----------|-----------------|-------------------|--------------------|----------|-----------|-----------------|-------------------|--------------------|
| simple.net     | 14       | 3        | 160,042         | 10,572,500        | 1,120,625          |     14     |     6      |         143,791        |       95,250            |       75,590,042             |
| countdown.net  | 37       | 8        | 678,667         | 155,478,500       | 4,937,917          |   37       |     10      |     209,959            |        595,916           |     3,852,091,876              |
| clock.net      | 87       | 13       | 912,250         | 1,072,885,042     | 37,903,584         |          |           |                 |                   |                    |



## Analysis
Answer the questions below.

### Is there deviation in the number of nets or layers from routing? If so, can you explain the deviation?
...

### How is your netlist performing compared to the instructors? What appears to be the dominant time constraint?
...

### How is your routing performing compared to the instructors? What appears to be the dominant time constraint?
...

### How is your layer minimization performing compared to the instructors? What appears to be the dominant time constraint?
...
