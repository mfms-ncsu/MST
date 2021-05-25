/**
 * The FibonacciHeap class implements the Fibonacci min-Heap data
 * structure for nodes that store instances of Vertices in
 * weighted graphs. This complex data structure has amortized
 * constant runtime over a series of operations for decreaseKey
 * and O(lg n) amortized runtime for extractMin, as well as 
 * constant worst-case runtime for insertion and merging two
 * Fibonacci Heaps.
 * 
 * The top level of a Fibonacci Heap is a circular list of nodes
 * called the root list. One of the elements in this list is the
 * minimum node in the heap, to which the Fibonacci Heap maintains
 * a pointer.
 */
public class FibonacciHeap implements HeapQueue {
	
	/** The pointer to the minimum node in the heap. */
	private Node min;
	/** The number of elements in the heap. */
	private int n;
	/** The array of nodes in the heap. */
	private Node[] nodes;
	
	/**
	 * Creates a new empty Fibonacci Heap.
	 * @param num_vertices - The maximum number of vertices
	 *                       that will be in the heap.
	 */
	public FibonacciHeap( int num_vertices ) {
		min = null;
		n = 0;
		nodes = new Node[ num_vertices ];
		for ( int i = 0; i < num_vertices; i++ ) {
			nodes[ i ] = new Node();
		}
	}
	
	/**
	 * Adds the given vertex as a node in the heap. The node
	 * is appended to the root list of the heap.
	 * @param v - The vertex to be inserted into the heap. 
	 * @return The number of comparisons performed.
	 */
	public long insert( Vertex v ) {
		
		// Initialize a new node storing the given vertex.
		Node n = nodes[ v.getIndex() ];
		n.setVertex( v );
		
		if ( this.min == null ) {
			// If the heap is empty, create a new empty root
			// list and add the new node to it. 
			n.setList( new CircularList() );
			n.getList().add( n );
			
			// Set the new node as the minimum of the heap.
			this.min = n;
		}
		else {
			// Otherwise, append the new node to the root list.
			this.min.getList().add( n );
			if ( n.getKey() < this.min.getKey() ) {
				// If this node is less than the current minimum,
				// set the min pointer to this node.
				this.min = n;
			}
		}
		this.n++;
		return 1;
	}

	/**
	 * Remove the minimum element from the heap and return it.
	 * @return The minimum element of the heap and the number of
	 *         comparisons performed.
	 */
	public ExtractResults extractMin() {
		
		// Initialize the comparison count.
		long comparisons = 0;
		
		// Set z to the current minimum Node.
		Node z = this.min;
		
		// If the heap is not empty, continue.
		if ( z != null ) {
			if ( z.getChild() != null ) {
				
				// Add each element of z's child list to the root list.
				Node current = z.getChild();
				int num_nodes = z.getChild().getList().size();
				for ( int i = 0; i < num_nodes; i++ ) {
					Node next = current.getRight();
					z.getList().add( current );
					current.setParent( null );
					current = next;
				}
			}
			// Remove z from the root list.
			z.getList().delete( z );
			
			// If z was the last element in the heap, there is
			// no node to set to the minimum, so set it to null.
			if ( z == z.getRight() ) {
				this.min = null;
			}
			else {
				// Otherwise, use the consolidate function to find the
				// new min and improve the heap structure to obtain
				// the desired amortized runtime.
				this.min = z.getRight();
				comparisons += this.consolidate();
			}
			this.n--;
		}

		// Return the minimum vertex and number of comparisons.
		ExtractResults results = new ExtractResults( z.getVertex(), comparisons );
		return results;
	}
	
	/**
	 * Reorganizes the root list of the heap so that the degree of
	 * each node is unique. If two nodes have the same degree, the one
	 * with the larger key is made the child of the other.
	 * @return The number of comparisons performed.
	 */
	private long consolidate() {
		
		// Initialize the number of comparisons performed.
		long comparisons = 0;
		
		// The maximum degree of any node in the heap is bounded above
		// by floor(log_{phi}(n)). The array for this method needs this
		// many elements plus one, so add one to the bound.
		int bound = (int) Math.floor( Math.log( this.n ) / Math.log( ( 1 + Math.sqrt( 5 ) ) / 2) ) + 1;
		
		// Create an array that will be used for consolidation. Each index
		// i contains the pointer to the only node in the heap permitted
		// to have degree i, if such a node exists.
		Node[] A = new Node[ bound ];
		for ( int i = 0; i < bound; i++ ) {
			A[ i ] = null;
		}
		
		// Iterate through the nodes in the root list.
		Node current = this.min;
		int num_roots = this.min.getList().size();
		for ( int i = 0; i < num_roots; i++ ) {
			Node x = current;
			Node next = current.getRight();
			int degree = x.getDegree();
			
			// As long as another node in the root list that has already
			// been processed has the same degree as this one, add the one
			// with the larger key to the root list of the other.
			while ( A[ degree ] != null ) {
				comparisons++;
				Node y = A[ degree ];
				if ( x.getKey() > y.getKey() ) {
					// Make sure x is the node with the smaller key.
					Node temp = x;
					x = y;
					y = temp;
				}
				this.heapLink( y, x );
				A[ degree ] = null;
				// Since the newly updated node in the root list now has
				// one more child, increment the degree so that the next
				// iteration of the while loop checks for any other nodes
				// in the root list with that increased degree.
				degree++;
			}
			A[ degree ] = x;
			current = next;
		}
		
		// Begin finding the new minimum node.
		this.min = null;
		
		// Iterate over the possible degrees of nodes in the root list.
		for ( int i = 0; i < bound; i++ ) {
			// If there is a node with this degree, continue.
			if ( A[ i ] != null ) {
				comparisons++;
				if ( this.min == null ) {
					// If a temporary minimum has not already been found,
					// make this one the minimum and make the root list
					// a new list containing just this node.
					A[ i ].setList( new CircularList() );
					A[ i ].getList().add( A[ i ] );
					this.min = A[ i ];
				}
				else {
					// If a temporary minimum has already been identified,
					// add this node to the root list. If this node's key
					// is less than that of the current minimum, make this
					// node the current minimum node.
					this.min.getList().add( A[ i ] );
					if ( A[ i ].getKey() < this.min.getKey() ) {
						this.min = A[ i ];
					}
				}
			}
		}
		// Return the number of comparisons performed.
		return comparisons;
	}
	
	/**
	 * This is a helper method that makes node y a child of
	 * node x.
	 * @param y - The node to be appended to x's child list.
	 * @param x - The node to whose child list y will be appended.
	 */
	private void heapLink( Node y, Node x ) {
		y.getList().delete( y );
		x.addChild( y );
		y.setMark( false );
	}
	
	/**
	 * Decrease the key of the given vertex to the given value.
	 * @param v - The vertex whose key is to be decreased.
	 * @param k - The new key value to be assigned to the vertex.
	 * @return The number of comparisons performed.
	 */
	public long decreaseKey( Vertex v, long k ) {
		
		// Initialize the comparison count.
		long comparisons = 0;
		
		// Update the key of vertex.
		Node x = v.getNode();
		x.setKey( k );
		
		// Set y to the parent of the node containing the given
		// vertex in the heap.
		Node y = x.getParent();
		if ( y != null && x.getKey() < y.getKey() ) {
			this.cut( x, y );
			this.cascadingCut( y );
			comparisons++;
		}
		
		// If the updated key makes the given vertex the minimum
		// node in the heap, make the min reference point to it.
		if ( x.getKey() < this.min.getKey() ) {
			this.min = x;
		}
		comparisons++;
		return comparisons;
	}
	
	/**
	 * This helper method removes x from the child list of y
	 * and adds x to the root list.
	 * @param x - The child of y to be added to the root list.
	 * @param y - The parent node of x.
	 */
	private void cut( Node x, Node y ) {
		// Delete x from y's child list.
		y.getChild().getList().delete( x );
		y.setDegree( y.getDegree() - 1 );
		
		// Add x to the root list.
		this.min.getList().add( x );
		x.setParent( null );
		x.setMark( false );
	}
	
	/**
	 * This helper method performs a new cut operation to sever
	 * y from its parent if y is not in the root list and y
	 * is marked.
	 * @param y - The node to which the cut operation might continue.
	 */
	private void cascadingCut( Node y ) {
		// Identify the parent of y.
		Node z = y.getParent();
		
		// If y is in the root list, do nothing.
		if ( z != null ) {
			if ( !y.getMark() ) {
				// If y is unmarked, mark it. This indicates that y
				// has had a child removed since the last time it
				// was relinked in the heap.
				y.setMark( true );
			}
			else {
				// Otherwise, the cut operation cascades to y and
				// its parent.
				cut( y, z );
				cascadingCut( z );
			}
		}
	}
	
	/**
	 * Indicates whether the heap is empty or not.
	 * @return True if the heap is empty, or false otherwise.
	 */
	public boolean isEmpty() {
		return this.n == 0;
	}

  /**
   * Returns the number of elements in the heap.
   * @return this.n - number of elements in the heap
   */
  public int getSize() {
    return this.n;
  }
  
  /**
   * Empties the heap to be used again.
   */
  public void reset() {
	  this.n = 0;
	  this.min = null;
  }

}