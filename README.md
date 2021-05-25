# MST
implementations of minimum spanning tree algorithms and infrastructure for experiments
The subdirectories are:

**FinalProject-Omicron** - contains Java implementations of various algorithms and data structures, including Fibonacci heaps, pairing heaps, and an implementation of the 1984 Fredman-Tarjan algorithm; *this is a final project for CSC 505, Spring 2021; authors: Yueming Hao, Mason Stevens, WeiRui Wang, Mitchell Young*

src - original source code for minimum spanning tree algorithms and the programs to generate random instances, written by Barry Peddycord with modifications by Yu Tang (Chinese exchange student) and Matt Stallmann; use `make` to compile everything

**src-generate** - a separate directory containing the programs needed to generate random graphs, geometric graphs, and Delauney triangulations (used for course projects and unrelated research); use `make` to compile everything

src-new - beginnings of a reorganization of the original source code; most notably to create a better interface for the graph ADT

scripts - various shell and python scripts to do large scale experiments and to verify the correctness (or at least equality) of algorithms

MST-Documents - various descriptions of algorithms and notes on their implementations
_____________________________________________________
Algorithm implementations used in experiments, and the corresponding executables (in src):

- ct_new.c (Cheriton-Tarjan, smallest component first)       ct
- kruskal_new.c (w/ Quicksort)                                             kruskal
- kruskal-h.c (w/ heap)                                                         kruskal-h
- pprim_new.c (w/ pairing heap)                                           pprim
- prim_new.c (w/ binary heap)                                              prim
