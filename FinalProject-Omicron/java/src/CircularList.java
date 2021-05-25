/**
 * The CircularList class implements a circular doubly-linked
 * list, each node of which is a node in the Fibonacci Heap
 * data structure. To make sure all insertions and deletions
 * run in constant time, all methods accept a node instead of
 * integer indices.
 */
public class CircularList {
	
	/** A reference to the "last" node in the circular list. */
	private Node tail;
	/** The number of elements in the list. */
	private int size;
	
	/**
	 * Creates an empty circular list.
	 */
	public CircularList() {
		this.tail = null;
		this.size = 0;
	}
	
	/**
	 * Adds the given node to the "end" of the list, making it
	 * the new tail.
	 * @param n - The node to be added to the list.
	 */
	public void add( Node n ) {
		// Since each node needs to know which list it is in, make
		// sure this value is updated upon adding it to this list.
		n.setList( this );
		if ( this.tail == null ) {
			// If the list is empty, the node to be added should have
			// left and right references pointing to itself.
			n.setLeft( n );
			n.setRight( n );
			this.tail = n;
		}
		else {
			// Otherwise, the node is neatly added to the list by
			// setting its left pointer to the previous tail, its
			// right pointer to the previous head of the list, and
			// fixing its neighboring node's sibling references.
			n.setLeft( this.tail );
			n.setRight( this.tail.getRight() );
			this.tail.getRight().setLeft( n );
			this.tail.setRight( n );
			this.tail = n;
		}
		this.size++;
	}
	
	/**
	 * Deletes the given node from the list. Note that the given node's
	 * various references are not wiped, which is important for the
	 * correctness of some of the other implementation code.
	 * @param n - The node to be deleted from the list.
	 */
	public void delete( Node n ) {
		if ( this.size == 1 ) {
			// If this is the only node in the list, make the list an
			// empty one.
			this.tail = null;
			this.size = 0;
			// Set the parent node's child pointer to null since it now
			// has no children.
			if ( n.getParent() != null ) {
				n.getParent().setChild( null );
			}
		}
		else if ( n == this.tail ) {
			// Otherwise, if the given node is the current tail, rearrange
			// the neighboring pointers and ensure the tail reference is
			// updated to point to the node preceding the one given.
			this.tail.getLeft().setRight( this.tail.getRight() );
			this.tail.getRight().setLeft( this.tail.getLeft() );
			this.tail = this.tail.getLeft();
			this.size--;
			// Set the parent node's child pointer to a sibling of the
			// node removed.
			if ( n.getParent() != null ) {
				if ( n.getParent().getChild() == n ) {
					n.getParent().setChild( n.getRight() );
				}
			}
		}
		else {
			// In all other cases, just fix the neighboring nodes'
			// sibling references to effectively cut this given node out of
			// the list.
			n.getLeft().setRight( n.getRight() );
			n.getRight().setLeft( n.getLeft() );
			this.size--;
			// Set the parent node's child pointer to a sibling of the
			// node removed.
			if ( n.getParent() != null ) {
				if ( n.getParent().getChild() == n ) {
					n.getParent().setChild( n.getRight() );
				}
			}
		}
	}
	
	/**
	 * Returns the number of nodes in the list.
	 * @return The number of nodes in the list.
	 */
	public int size() {
		return this.size;
	}
	
	/**
	 * Returns the "first" element in the circular list.
	 * @return The "first" element in the circular list.
	 */
	public Node getFirst() {
		if ( tail == null ) {
			return null;
		}
		return tail.getRight();
	}
	
	/**
	 * Prints the contents of the list to standard output, which
	 * can be helpful in troubleshooting.
	 */
	public void print() {
		Node n = this.getFirst();
		for ( int i = 0; i < this.size; i++ ) {
			System.out.print( n.getVertex().getIndex() + " " );
			n = n.getRight();
		}
		System.out.println();
	}

}
