import java.util.Arrays;

/**
 * This class implements a Binary Heap structure that can be used to store
 * our vertices in a Pirority Queue like object. It is implemented like most
 * array based binary heaps, the only difference being that we keep a second
 * array which maps each vertex stored in the heap to its corresponding index
 * in the heap array. This allows for the constant time access to vertices in
 * the heap necessary for an efficient decreaseKey operation.
 * 
 * Note that this Binary Heap implements our HeapQueue interface. As such, it
 * implements all the methods required for both the Prim-Jarkin and Fredman-
 * Tarjan algorithms. This includes the following operations:
 *    - isEmpty
 *    - getSize
 *    - insert
 *    - extractMin
 *    - decreaseKey
 *    - reset
 * For this particular Binary Heap implementation, we should note that the
 * insert, decreaseKey, and extractMin operations all run in O(lg(n)) time.
 * And to ensure this is the case, all these operations return the number of
 * comparisons between vertices used to perform the operation. These counts
 * are then tracked in the Prim-Jarkin and Fredman-Tarjan algorithms.
 */
public class BinaryHeap implements HeapQueue {

  // instance fields
  private Vertex[] heap;
  private int[] indices;
  public int capacity;
  public int size;

  /**
   * Instantiates a new Binary Heap structure using the given capacity.
   * @param capacity - maximum number of vertices that the heap can store
   */
  public BinaryHeap(int capacity) {
    this.heap = new Vertex[capacity];
    this.indices = new int[capacity];
    Arrays.fill(this.indices, -1);
    this.capacity = capacity;
    this.size = 0;
  }

  /**
   * Method for checking if the heap is empty. Does so by just checking if the
   * sotred size if equal to 0.
   * @return boolean indicating if heap empty
   */
  public boolean isEmpty() {
    return this.size == 0; 
  }

  /**
   * Returns the number of elements in the heap.
   * @return number of elements in the heap
   */
  public int getSize() {
    return this.size;
  }

  /**
   * Method for checking if a vertex is contained in the heap. Specifically, we
   * test if the vertex has been inserted into the heap since the last time
   * the heap was reset. This is accomplished by checking the the vertex is 
   * stored in the heap itself (index >= 0), and that it is stored in a position
   * that is valid for the given heap size (index < this.size). Framing vertex
   * containment in this manner allows us to essentially ignore old vertices in
   * the heap and efficiently reset the heap without removing vertices.
   * @param vertex - vertex we are checking
   * @return boolean indicating if the vertex is tracked in the heap
   */
  public boolean containsVertex(Vertex vertex) {
    int index = this.indices[vertex.getIndex()];
    return index >= 0 && index < this.size; 
  }


  /**
   * Inserts the given vertex into the heap.
   * @param vertex - vertex to be inserted
   * @return number of comparisons performed during insert operation
   */
  public long insert(Vertex vertex) {

    // add Vertex to end of heap if not already in the heap
    if (!this.containsVertex(vertex)) {
      // add to end of heap
      this.heap[this.size] = vertex;
      this.indices[vertex.getIndex()] = this.size;
      this.size++;
    }

    // move vertex to proper location using bubbleUp
    return this.bubbleUp(vertex);

  }


  /**
   * Moves a vertex up the heap tree structure by comparing against its
   * parent until we reach a parent that is smaller.
   * @param vertex - vertex to be moved up the heap
   * @return number of comparisons performed during the operation
   */
  public long bubbleUp(Vertex vertex) {

    // initialize comparisons to keep track of
    long comparisons = 0;

    // find vertex position
    int currentIndex = this.indices[vertex.getIndex()];

    // propogate vertex up the heap while parent is larger
    while (currentIndex > 0) {

      // grab parent
      int parentIndex = (currentIndex - 1) / 2;
      Vertex parentVertex = this.heap[parentIndex];

      // if parent Index is not larger, then we are done
      if (parentVertex.getDist() <= vertex.getDist()) {

        // update comparisons and end loop
        comparisons++;
        break;

      }
      // else keep propogating vertex up heap 
      else {

        // update comparisons
        comparisons++;
  
        // switch vertex with parent
        this.heap[currentIndex] = parentVertex;
        this.heap[parentIndex] = vertex;
        this.indices[parentVertex.getIndex()] = currentIndex;
  
        // update indices
        currentIndex = parentIndex;

      }

    }

    // set final key for vertex
    this.indices[vertex.getIndex()] = currentIndex;

    // return comparisons
    return comparisons;

  }

  
  /**
   * Decreases the key value for the given vertex, stored as the dist
   * value in the vertex, and then moves the vertex to its proper position
   * in the heap using the bubbleUp operation.
   * @param vertex - vertex to be modified
   * @param newKey - new key/dist value for vertex
   * @return number of comparisons performed during the operation
   */
  public long decreaseKey(Vertex vertex, long newKey) {
    // change dist in vertex
    vertex.setDist(newKey);
    // bubble up vertex to proper position
    return this.bubbleUp(vertex);
  }

  
  /**
   * Removes the minimum key vertex stored in the heap, which should
   * be the first element in the heap array. Then re-heapifies the heap
   * by placing the last element at the root and performing a bubbleDown
   * operation on it.
   * @return number of comparisons performed during the operation
   */
  public ExtractResults extractMin() {

    // initialize results
    ExtractResults results = new ExtractResults(null, 0);

    // extract root and update heap if heap is not empty
    if (this.size > 0) {

      // extract head of heap
      Vertex min = this.heap[0];
      results.vertex = min;
      this.indices[min.getIndex()] = -1;
      this.size--;
      
      // if heap is now empty then set root to null
      if (size == 0) {
        this.heap[0] = null;
      }
      // else replace root of heap with last element if heap is not empty
      else {
  
        // grab last vertex in heap and place at head
        Vertex lastVertex = this.heap[size];
        this.heap[size] = null;
        this.heap[0] = lastVertex;
        this.indices[lastVertex.getIndex()] = 0;
    
        // propogate vertex to proper location in heap using bubbleDown
        results.comparisons += this.bubbleDown(lastVertex);
      
      }

    } 

    // return results
    return results;

  }

  
  /**
   * Moves a vertex down the heap tree structure by comparing against its
   * children until we reach children that are larger.
   * @param vertex - vertex to be moved down the heap
   * @return number of comparisons performed during the operation
   */
  public long bubbleDown(Vertex vertex) {

    // initialize comparisons to keep track of
    long comparisons = 0;

    // find vertex position
    int currentIndex = this.indices[vertex.getIndex()];

    // propogate vertex down the heap while larger than its children
    int leftIndex = currentIndex*2 + 1;
    int rightIndex = currentIndex*2 + 2;
    while (leftIndex < this.size) {

      // grab vertices
      Vertex leftVertex = this.heap[leftIndex];
      Vertex rightVertex = this.heap[rightIndex];

      // determine min vertex
      int minIndex = currentIndex;
      Vertex minVertex = vertex;
      if (leftVertex != null && leftVertex.getDist() < vertex.getDist()) {
        minIndex = leftIndex;
        minVertex = leftVertex;
      }
      comparisons++;
      if (rightVertex != null && rightVertex.getDist() < minVertex.getDist()) {
        minIndex = rightIndex;
        minVertex = rightVertex;
      }
      comparisons++;

      // if vertex is min then we are done
      if (minIndex == currentIndex) break;
      // else swap vertices and update indices
      else {

        // swap vertex with min
        this.heap[currentIndex] = minVertex;
        this.heap[minIndex] = vertex;

        // update indices
        this.indices[minVertex.getIndex()] = currentIndex;
        currentIndex = minIndex;
        leftIndex = currentIndex*2 + 1;
        rightIndex = currentIndex*2 + 2;

      }

    }

    // set final key for vertex
    this.indices[vertex.getIndex()] = currentIndex;

    // return comparisons
    return comparisons;

  }

  /**
   * Resets the heap structure so that it can essentially be considered empty.
   * This allows us to then reuse the heap for multiple iterations of the
   * Prim-Jarkin algorithm as long as the same set of vertices are being stored.
   */
  public void reset() {
    this.size = 0;
  }

  
}
