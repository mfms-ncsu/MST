/**
 * The Node class represents an element in a Fibonacci Heap, in
 * which the heap is designed to store vertices in a weighted
 * graph for shortest paths or minimum spanning tree algorithms. 
 * Each node has a reference to its parent in the heap, a reference
 * to one of its children in the heap, a reference to the list of
 * nodes that it is a part of (either the root list or the child list
 * of its parent node), and references to its siblings in its list.
 * These references to its siblings enable the Node to also represent
 * elements of a CircularList, which is a circular doubly-linked list.
 * 
 * Finally, the Node class has the degree and mark fields to
 * facilitate the Fibonacci Heap implementation. And, of course, it
 * has a reference to its corresponding Vertex.
 */
public class Node {
	
	/** The reference to the node after this node in a root/child list. */
	private Node left;
	/** The reference to the node before this node in a root/child list. */
	private Node right;
	/** The reference to this node's parent in the Fibonacci Heap. */
	private Node parent;
	/** The reference to one of this node's children in the Fibonacci heap. */
	private Node child;
	/** The number of elements in this node's child list. */
	private int degree;
	/** True if this node has lost a child since the last time it was made the
	 *  child of another node. */
	private boolean mark;
	/** The vertex stored in this node of the Fibonacci Heap. */
	private Vertex vertex;
	/** The root/child list that this node is a part of. */
	private CircularList list;
	
	/**
	 * Instantiates a new Node with the given values.
	 * @param l - The node preceding this node in a root/child list.
	 * @param r - The node following this node in a root/child list.
	 * @param p - This node's parent in the heap.
	 * @param c - One of this node's children in the heap.
	 * @param d - The degree of this node.
	 * @param m - Whether or not this node is marked.
	 * @param v - The vertex to be stored in this node.
	 * @param cl - The root/child list that this node is a part of.
	 */
	public Node( Node l, Node r, Node p, Node c, int d, boolean m, Vertex v, CircularList cl ) {
		this.left = l;
		this.right = r;
		this.parent = p;
		this.child = c;
		this.degree = d;
		this.mark = m;
		this.vertex = v;
		this.list = cl;
	}
	
	/**
	 * Initializes a new Node with default values.
	 */
	public Node() {
		this( null, null, null, null, 0, false, null, null );
	}

	public Node getLeft() {
		return left;
	}

	public void setLeft(Node left) {
		this.left = left;
	}

	public Node getRight() {
		return right;
	}

	public void setRight(Node right) {
		this.right = right;
	}

	public Node getParent() {
		return parent;
	}

	public void setParent(Node parent) {
		this.parent = parent;
	}

	public Node getChild() {
		return child;
	}

	public void setChild(Node child) {
		this.child = child;
	}
	
	/**
	 * Adds the given Node as a child of this Node. If this Node
	 * does not already have a child, a new child list must be
	 * created and the given node added to it. Otherwise, the
	 * given node can just be appended to the list.
	 * @param child - The node to be made a child of this node.
	 */
	public void addChild( Node child ) {
		// Make sure the child's parent pointer references this Node.
		child.setParent( this );
		
		if ( this.child == null ) {
			// If this Node has no children, add the given child to a new
			// root/child list.
			child.setList( new CircularList() );
			child.getList().add( child );
			this.child = child;
		}
		else {
			// Otherwise, just add the given child to the root/child list.
			this.child.getList().add( child );
		}
		
		this.degree++;
	}

	public int getDegree() {
		return degree;
	}

	public void setDegree(int degree) {
		this.degree = degree;
	}

	public boolean getMark() {
		return mark;
	}

	public void setMark(boolean mark) {
		this.mark = mark;
	}
	
	public Vertex getVertex() {
		return this.vertex;
	}
	
	/**
	 * Sets the Vertex that this Node points to to the one
	 * given. Since each Vertex also contains a reference to
	 * its corresponding Node, the Vertex's node pointer must
	 * also be updated.
	 * @param v - The Vertex to be stored in this Node.
	 */
	public void setVertex( Vertex v ) {
		v.setNode( this );
		this.vertex = v;
		this.degree = 0;
		this.mark = false;
		this.list = null;
		this.left = null;
		this.right = null;
		this.parent = null;
		this.child = null;
	}
	
	/**
	 * The Nodes of the Fibonacci Heap are keyed by the distance
	 * value stored in their corresponding Vertices, so this
	 * provides an easier way to obtain the distance associated
	 * with the Vertex stored in this Node.
	 * @return The smallest known distance to the Vertex stored
	 * in this Node.
	 */
	public long getKey() {
		if ( this.vertex != null ) {
			return this.vertex.getDist();
		}
		return Long.MAX_VALUE;
	}
	
	/**
	 * The Nodes of the Fibonacci Heap are keyed by the distance
	 * value stored in their corresponding Vertices, so this
	 * provides an easier way to set the distance associated
	 * with the Vertex stored in this Node.
	 * @param key - The new key value to be stored in this Node's
	 * corresponding Vertex.
	 */
	public void setKey( long key ) {
		if ( this.vertex != null ) {
			this.vertex.setDist( key );
		}
	}
	
	public CircularList getList() {
		return this.list;
	}
	
	public void setList( CircularList cl ) {
		this.list = cl;
	}

}
