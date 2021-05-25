
################################################################################
# CSC-505-P3
################################################################################


## Collaborators
################

- Yueming Hao: yhao24@ncsu.edu
- Mason Stevens: mtsteve3@ncsu.edu
- WeiRui Wang: wnwang@ncsu.edu
- Mitchell Young: mgyoung@ncsu.edu


## Requirements
################

- JDK8 (Java version 8 or higher development environment including compiler
and runtime)


## Compilation
##############

The shell script `run_compile.sh` has been provided to easily compile all
included java files and place them in the `java/bin/` directory. For this
script to work properly, please run the script from the root directory of the
project (the directory this README is in), as shown in the below command.

```bash
bash run_compile.sh
```


## Usage
########

The shell script `run_mst.sh` has been provided to easily run each of our
minimum spanning tree algorithms using the desired data structure for the
priority queue. To work properly, this shell script must be run from the root
directory of the project. Please follow the below schema when running this
script.

```bash
bash run_mst.sh {pj, ft} {bin, fib, pair} {.gph input_file}
```

Note that the script requires 3 arguments be passed in. The first argument
specifies the minimum spanning tree algorithm used according to the below
schema:
  - "pj"    =>    Prim-Jarkin Algorithm
  - "ft"    =>    Fredman-Tarjan Algorithm
The second specifies the heap data structure used as the priority queue in the
chosen algorithm. The below schema indicates what inputs correspond to each
data structure:
  - "bin"   =>    Binary Heap
  - "fib"   =>    Fibonacci Heap
  - "pair"  =>    Pairing Heap
Lastly, the third argument specifies the .gph file containing the details of the
graph that the algorithm will construct and find the minimum spanning tree for.
This file must be a .gph format file for the algorithms to work properly. 

The script will then the weight of the resulting minimum spanning tree 
to Standard Out. Additionally, the total runtime in seconds and the total
number of comparisons required to perform the algorithm will be printed to
Standard Error. Both of these outputs can be supressed by redirecting them to
/dev/null. Below is an example command used to run this script and the expected
output to Standard Error.

Ex. Command
```bash
bash run_mst.sh pj fib dual_8_12-normalized.gph
```

Expected Output
```bash
Minimum Weight   30
Runtime          0.1
Comparisons      62
```

## Input and Output formats
###########################

The input format for the programs is a `.gph` file describing the graph on
which the algorithms should operate.

The output format for the program is shown in the "Expected Output" section
above. The weight of the minimum spanning tree of the graph given in the
input is output to Standard Output. The runtime of the algorithm and the
number of comparisons it performs in finding the minimum spanning tree
are output to Standard Error. The runtime is reported to the nearest tenth
of a second, and number of comparisonsn is reported exactly.

## Code Overview
################

While there are many code files, they can be grouped according to their
function in the project.

**Graph Data Structure**
There are a few graph data structure files, a couple of which are remnants
of our Project 2 code base and earlier versions of our experiment. The
`GraphAdjList.java` and `GraphAdjMatrix.java` files are not used in the
current algorithm implementations, but they define basic adjacency list
and adjacency matrix data strucutres, respectively. The
`GraphAdjListContractable.java` file provides an improved adjacency
list graph data structure that is more memory-efficient and also
implements a contraction operation. This is the graph data structure
used in the current algorithm implementations, and indeed necessary for
the Fredman-Tarjan algorithm.

The `GraphAdjList.java` and `GraphAdjMatrix.java` classes depend on the
`Vertex.java` and `Edge.java` classes, which define Vertex and Edge 
objects for use by the graph and minimum spanning tree algorithms.
Depending on the changes to be made, a user may wish to add or remove
data or methods for these classes. The `GraphAdjListContractable.java`
class only depends on the `Vertex.java` class, and instead uses simple
arrays to represent edges. This, of course, could be modified.

** Queue Interface**
The `HeapQueue.java` file defines a heap interface that makes it easy
to switch which heap is used for the minimum spanning tree algorithms.
The heap implementations can be easily modified by changing the
respective file, but adding a new method would require adding that
method to the Queue interface and including a similar method in the
other heap data structures.

**Binary Heap Data Structure**
The binary heap is implemented entirely by the `BinaryHeap.java` file.

**Fibonacci Heap Data Structure**
The `FibonacciHeap.java` class provides the high-level implementation
of the Fibonacci Heap data structure. It relies on the
`CircularList.java` class and `Node.java` classes to define some of
the lower-level operations involved in managing the complex data
structure.

**Pairing Heap Data Structure**
All the classes needed for the Pairing Heap are defined in the
`PairingHeap.java` class itself. It does depend on a couple
smaller classes, particularly the `PairingNode` class that defines
a custom node, but these are defined as inner classes within the
`PairingHeap.java` file. 

**Prim-Jarnik Algorithm**
The Prim-Jarnik algorithm is implemented in its entirety by
the `PrimJarnik.java` class. It only relies on the data structures
defined above. The code checks the arguments provided to the
`main` function in order to determine which of the heap data
structures to use.

**Fredman-Tarjan Algorithm**
The Fredman-Tarjan algorithm is implemented by the
`FredmanTarjan.java` class. Part of this requires the maintenance
of a set of vertices that have not yet been connected to any
component. This is implemented efficiently by the `VertexSet.java`
class. 

**Project Utilities**
Finally, we have a couple of utilities used to facilitate input,
output, and other details of the experiments. The
`GraphFactory.java` class implements methods for reading
GraphAdjList and GraphAdjMatrix objects from a `.gph` file. The
`GraphAdjListContractable.java` class, howeve, implements its
own input-parsing method. The `MSTResults.java` class is used
to keep track of important information related to the
algorithms' execution and then report it, particularly the
runtime and number of comparisons.
