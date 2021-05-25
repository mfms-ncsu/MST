/**
 * This class implements a Pairing Heap structure that can be used to store
 * our vertices in a Pirority Queue like object. It works by storing each
 * vertice in a pairing node object, which are all in turn stored in a binary
 * tree like structure. Only the root of this tree is tracked, but we also store
 * an array that maps from any given vertex to its corresponding pairing node
 * in the tree. This allows us to access each node in constant time, which is
 * necessary for an efficient decreaseKey operation.
 * 
 * Furthermore, since this heap will need to be used for multiple iterations
 * of the Prim-Jarkin algorithm within the Fredman-Tarjan algorithm, we have
 * modified the heap to be re-usable. To accomplish this, we initialize all n
 * pairing nodes in the tree when the data-structure is first created. Then
 * we simply manipulate the pointers in these datastructures as new vertices
 * are added and removed. By doing so, we never need to delete or recreate
 * pairing nodes between subsequent uses in the Fremdan-Tarjan algorithm.
 * 
 * Note that this Pairing Heap implements our HeapQueue interface. As such, it
 * implements all the methods required for both the Prim-Jarkin and Fredman-
 * Tarjan algorithms. This includes the following operations:
 *    - isEmpty
 *    - getSize
 *    - insert
 *    - extractMin
 *    - decreaseKey
 *    - reset
 * For this particular Pairing Heap implementation, we should note that the
 * insert and decreaseKey operations run in O(1) time, while the extractMin
 * operation runs in O(n) time in the worst case but should amortize to O(lg(n))
 * time over many operations. To ensure this is the case, all these operations 
 * return the number of comparisons between vertices used to perform the
 * operation. These counts are then tracked in the Prim-Jarkin and Fredman-
 * Tarjan algorithms.
 */
public class PairingHeap implements HeapQueue {

  // instance fields
  private PairingNode root;
  public int size;
  private PairingNode[] nodePointers;
  public int capacity;

  /**
   * Constructors a pairing heap using the given capacity. This creates
   * an empty pairing heap with maximum allowable elements equal to the
   * capacity.
	 * @param capacity - Maximum number of vertices that can be stored in the heap
   */
  public PairingHeap(int capacity) {
    this.size = 0;
    this.capacity = capacity;
    this.nodePointers = new PairingNode[capacity];
    for ( int i = 0; i < capacity; i++ ) {
    	this.nodePointers[ i ] = new PairingNode();
    }
  }

  /**
   * Sub-Class for representing the individual nodes in the pairing heap.
   * Each node contains 3 pointers. One pointer to the node's first child, which
   * is essentially the left child in the binary tree. One pointer to the node's
   * next sibling, which is stored as the right child in the binary tree. And
   * lastly, a pointer to the nodes parent in the binary tree which is necessary
   * for an efficient decreaseKey operation.
   */
  private class PairingNode {

    // instance fields
    public Vertex vertex;
    public PairingNode parent;
    public PairingNode firstChild;
    public PairingNode nextSibling;

    /**
     * Constructor for creating a new pairing node for the given Vertex.
     * Note that it does not set any parent, children, or siblings.
     * @param vertex - vertex we want to store in the pairing node
     */
    public PairingNode(Vertex vertex) {
      this.vertex = vertex;
    }
    
    /**
     * Constructor for creating an empty pairing node that does not yet contain
     * a vertex.
     */
    public PairingNode() {
    }
    
    /**
     * Stores the given vertex in the pairing node.
     * @param vertex - vertex we want to store in the pairing node
     */
    public void setVertex(Vertex vertex) {
    	this.vertex = vertex;
    	this.parent = null;
    	this.firstChild = null;
    	this.nextSibling = null;
    }

  }

  /**
   * Sub-Class for returning PairingNode and comparison values from certain
   * methods.
   */
  private class LinkResults {

    // instance fields
    public PairingNode node;
    public long comparisons;

    /**
     * Constructor for LinkResults instance
     * @param node - root of the tree created by linking pairing nodes
     * @param comparisons - vertex comparisons required for the operation
     */
    public LinkResults(PairingNode node, long comparisons) {
      this.node = node;
      this.comparisons = comparisons;
    }

  }

  /**
   * Returns boolean value indicating if heap is empty or not. Does so by
   * simmply checking if the size is greater than 1.
   * @return boolean value indicating if the heap is empty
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
   * Determines if given vertex is already contained in the heap.
   * @param vertex - vertex we are checking for containment
   * @return boolean value indicating if vertex is in the heap
   */
  public boolean containsVertex(Vertex vertex) {
    return this.nodePointers[vertex.getIndex()] != null;
  }

  /**
   * Insert new vertex into the pairing heap. Returns the number of comparisons
   * between vertices required to insert the vertex into the heap. Will throw
   * an Exception when attempting to insert a vertex into a heap that is at
   * capacity. Insert works by first placing the vertex in its assigned
   * pairing node and then linking it with the root.
   * @param vertex - vertex to be inserted
   * @return number of vertex comparisons performed by the operaton
   */
  public long insert(Vertex vertex) throws IllegalArgumentException {

    // if capacity has not been reached then insert vertex into the heap
    if (this.size < this.capacity) {
  
      // increase size of heap
      this.size++;

      // create new node for containing the given vertex we are inserting
      PairingNode newNode = this.nodePointers[ vertex.getIndex() ];
      newNode.setVertex( vertex );
  
      // set new node as the root if the tree is empty
      if (this.root == null) {
        this.root = newNode;
        return 0;
      }
      // else link new node to root of tree
      else {
        LinkResults linkResults = this.linkNodes(this.root, newNode);
        this.root = linkResults.node;
        return linkResults.comparisons;
      }

    }
    // else throw error saying vertex capacity has been reached
    else {
      throw new IllegalArgumentException("Attempting to Insert into Pairing Heap at Capacity");
    }

  }

  /**
   * Link two nodes together by making the vertex with the smaller key the
   * parent, and the larger vertex the first child of the parent. Ties are
   * split arbitrarily by making the first node the parent. This method assumes
   * that the firstNode is non-null and the parent of these nodes will be the
   * parent of the firstNode.
   * @param firstNode - first node we are linking (generally the root of the heap)
   * @param secondNode - second node we are linking (generally the node being inserted or decreased)
   * @return number of vertex comparisons performed by the operaton
   */
  private LinkResults linkNodes(PairingNode firstNode, PairingNode secondNode) {

    // initialize object for storing results of linking operation
    LinkResults results = new LinkResults(firstNode, 0);

    // link nodes if second node is not null
    if (secondNode != null) {

      // update comparisons
      results.comparisons++;

      // if secondNode is smaller then make firstNode a child of the secondNode 
      if (firstNode.vertex.getDist() > secondNode.vertex.getDist()) {
  
        // make firstNode the firstChild of the secondNode
        secondNode.parent = firstNode.parent;
        firstNode.parent = secondNode;
        firstNode.nextSibling = secondNode.firstChild;
        if( firstNode.nextSibling != null ) {
          firstNode.nextSibling.parent = firstNode;
        }
        secondNode.firstChild = firstNode;  
  
        // make secondNode the node to be returned
        results.node = secondNode;  
  
      }
      // else make secondNode a child of the firstNode
      else {
  
        // make secondNode the firstChild of the firstNode
        secondNode.parent = firstNode;
        firstNode.nextSibling = secondNode.nextSibling;
        if( firstNode.nextSibling != null ) {
          firstNode.nextSibling.parent = firstNode;
        }
        secondNode.nextSibling = firstNode.firstChild;
        if( secondNode.nextSibling != null ) {
          secondNode.nextSibling.parent = secondNode;
        }
        firstNode.firstChild = secondNode; 
  
        // make firstNode the node to be returned
        results.node = firstNode;  
  
      }

    }

    // return results
    return results;
  
  }

  /**
   * Method for decreasing the key of the given vertex to the given value. Will
   * throw an Exception if the given vertex is not in the heap or the given key
   * value is not less than the current key value. Performs operation by changing
   * the key, cutting the node containing the vertex from its place in the
   * pairing heap, and then linking it with the root.
   * @param vertex - vertex we are modifying
   * @param newDist - new key/dist value for the vertex
   * @return number of vertex comparisons performed by the operaton
   */
  public long decreaseKey(Vertex vertex, long newDist) throws IllegalArgumentException {

    // throw Exception if newDist is not smaller than current vertex dist
    if (vertex.getDist() <= newDist) {
      throw new IllegalArgumentException("Attempted to Deacrese-Key Using a Larger Key Value");
    }

    // throw Exception if vertex is not in the heap
    if (!this.containsVertex(vertex)) {
      throw new IllegalArgumentException("Attempted to Deacrese-Key for Vertex Not in Heap");
    }

    // update value of the vertex
    vertex.setDist(newDist);

    // if this vertex the root, then no work needs to be done
    if (vertex.getIndex() == this.root.vertex.getIndex()) {
      return 0;
    }
    // else we need to cut this nodes link to its parent and link it to the root
    else {

      // grab node that contains this vertex
      PairingNode currentNode = this.nodePointers[vertex.getIndex()];

      /* Steps below cut the link between this node and its parent/siblings */
      // ================================================================== //
      // link this node's next sibling to its parent
      if( currentNode.nextSibling != null ) {
        currentNode.nextSibling.parent = currentNode.parent;
      }
      // if this node is the firstChild of its parent, then set the next sibling as this first child
      if( currentNode.parent.firstChild == currentNode ) {
        currentNode.parent.firstChild = currentNode.nextSibling;
      }
      // else set the next sibling as the parent's next sibling
      else {
        currentNode.parent.nextSibling = currentNode.nextSibling;
      }
      // cut the link to next sibling
      currentNode.nextSibling = null;
      // // cut the link to parent
      // currentNode.parent = null;
      // ================================================================== //

      // link node with the root of the heap
      LinkResults linkResults = this.linkNodes(this.root, currentNode);

      // set root and return comparisons
      this.root = linkResults.node;
      return linkResults.comparisons;

    }

  }

  /**
   * Returns the vertex with the smallest key/dist value which is stored in the
   * root.
   * @return vertex at the root of the heap
   */
  public Vertex getMin() {
    return this.root.vertex;
  }

  /**
   * Extracts the root of the heap which is the vertex with the smallest key
   * value. Throws Exception if attempting to Extract-Min from an emtpy heap.
   * Performs this extraction by removing the root of the tree, which then
   * leaves us with a forest of trees, one for each child of the root. These
   * children are combined to form the new tree by linking them in two passes.
   * On the first/forward pass we consecutive pairs of nodes. On the reverse/second
   * pass we then link all the nodes together, sequentially. By doing so, the
   * operation makes the heap self-adjusting.
   * @return ExtractResults which contains the removed vertex and the number
   * of comparisons required for the operation.
   */
  public ExtractResults extractMin() throws NullPointerException {

    // throw exception if heap is empty
    if (this.size == 0) {
      throw new NullPointerException("Attempting to Extract-Min from Empty Heap");
    }

    // initialize extract results to return
    ExtractResults results = new ExtractResults(this.root.vertex, 0);

    // cut links between root and its children
    if (this.root.firstChild == null) {
      this.root = null;
    } else {

      // grab firstChild and cut links to root
      PairingNode firstChild = this.root.firstChild;
      this.root.firstChild = null;                                              // not sure if this line is necessary
      firstChild.parent = null;                                                 // not sure if this line is necessary
      
      // link siblings to form new heap structure
      LinkResults linkResults = this.linkSiblings(firstChild);

      // set new heap root and update comparisons
      this.root = linkResults.node;
      results.comparisons += linkResults.comparisons;

    }

    // update size of the heap
    this.size--;

    // return results
    return results;

  }

  /**
   * Links all siblngs starting with the given first child to form a new
   * heap structure. Does so using a forward pass where consecutive pairs of
   * siblings are linked, followed by a backward pass where all siblings are
   * linked consecutively. This results in a self balancing tree. Note this
   * method is the primary method used in the extractMin method.
   * @param firstChild - leftmost child of the root previously removed
   * @return LinkResults containing the root of new heap and the number of
   * comparisons performed during the operation
   */
  private LinkResults linkSiblings(PairingNode firstChild) {

    // initialize results to return
    LinkResults results = new LinkResults(firstChild, 0);

    // link siblings if the first child has siblings
    if (firstChild.nextSibling != null) {

      // forward pass: link consecutive pairs of siblings
      PairingNode currentNode = firstChild;
      while (currentNode.nextSibling != null) {

        // link current node and its next sibling
        LinkResults linkResults = this.linkNodes(currentNode, currentNode.nextSibling);

        // update comparisons
        results.comparisons += linkResults.comparisons;

        // update currentNode
        if (linkResults.node.nextSibling == null) {
          currentNode = linkResults.node;
        } else {
          currentNode = linkResults.node.nextSibling;
        }

      }

      // backward pass: link all siblings together
      while (currentNode.parent != null) {

        // link current node and its parent
        LinkResults linkResults = this.linkNodes(currentNode.parent, currentNode);

        // update comparisons
        results.comparisons += linkResults.comparisons;

        // update currentNode
        currentNode = linkResults.node;

      }

      // set currentNode as new root in results
      results.node = currentNode;

    }

    // return results
    return results;

  }
  
  /**
   * Resets the heap so it can be considered empty and re-used in future
   * iterations of the Fredman-Tarjan algorithm. To do so, simply set the size
   * to 0 and the root node to null.
   */
  public void reset() {
	  this.size = 0;
	  this.root = null;
  }

}
