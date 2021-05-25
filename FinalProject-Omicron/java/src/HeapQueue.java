/**
 * Interface for representing an abstract priority queue. Each of the heap
 * data structures we build will implement this interface. Specifically, each
 * heap type (Binary, Fibonacci, and Pairing) will all include the public
 * classes listed below including:
 *    - isEmpty
 *    - getSize
 *    - insert
 *    - extractMin
 *    - decreaseKey
 *    - reset
 * Each of the above methods is necessary to run the Prim-Jarnik and Fredman-
 * Tarjan algorithms.
 */
interface HeapQueue {
  
  // check if priority queue is empty
  boolean isEmpty();

  // returns number of elements in queue
  int getSize();

  // insert new Vertex into queue
  long insert(Vertex vertex);

  // remove minimum key Vertex from queue
  ExtractResults extractMin();

  // decrease the key value for the given Vertex
  long decreaseKey(Vertex vertex, long newDist);
  
  // empty the heap to be used my the next Fredman-Tarjan iteration.
  void reset();

}
