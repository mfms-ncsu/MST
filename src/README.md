# Implementations of minimum spanning tree algorithms

* there are serious bugs in all of the implementations of Prim's algorithm: prim, pprim, and vprim; the latter appears to be only partially implemented

* if weights in the input file are too large, the total weight could end up negative

* deal_comment is deprecated, but its definition still appears in most of the sources

* there are a lot of warnings related to size_t versus int