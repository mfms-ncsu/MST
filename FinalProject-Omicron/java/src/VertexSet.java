import java.util.Arrays;
import java.util.Random;
import java.lang.IndexOutOfBoundsException;

/**
 * Class used for keeping a set of vertices from which we can check inclusiom,
 * insert an element, remove an element, and grab a random element all in O(1)
 * time. To accomplish this, the array keeps two arrays, one for storing the
 * vertices and the other for mapping a vertex to its index in the first. The
 * operations on these arrays are such that all m vertices stored in the Set
 * are always stored in the first m positions of the vertex array. Thus,
 * allowing us to randomly select one in constant time. The second array is
 * then used to always index these vertices in constant time.
 */
public class VertexSet {
  
  // instance fields
  public int capacity;
  public int size;
  private Vertex[] vertexSet;
  private int[] indices;

  /**
   * Initializes an empty VertexSet using the given capacity.
   * @param capacity - maximum allowed vertices in the set
   */
  public VertexSet(int capacity) {
    this.capacity = capacity;
    this.size = 0;
    this.vertexSet = new Vertex[capacity];
    this.indices = new int[capacity];
    Arrays.fill(this.indices, -1);
  }

  /**
   * Method for determining if the set is empty.
   * @return - true if empty, else false
   */
  public boolean isEmpty() {
    return this.size == 0;
  }

  /**
   * Method for determining if the set contains the given vertex. Note that
   * the vertex may actually be stored in our arraySet, but is not considered as
   * being contained if it is in some position with index >= this.size. This
   * allows us to avoid removing vertices when we reset the object, because
   * we can essentially ignore previously stored vertices. In otherwords, this
   * lets us check if the vertex has been added SINCE the last reset, which
   * is what we are really interested in.
   * @param vertex - vertex we want to check to see if it is in the set
   * @return - boolean True if in the set and false otherwise
   */
  public boolean contains(Vertex vertex) {
    int index = this.indices[vertex.getIndex()];
    return index >= 0 && index < this.size;
  }

  /**
   * Inserts new vertex into the set
   * @param vertex - vertex to be added
   */
  public void insert(Vertex vertex) {
    if (this.size >= this.capacity) {
      throw new IndexOutOfBoundsException("Attempted to add Vertex to Set at Capacity");
    } else if (this.contains(vertex)) {
      throw new IndexOutOfBoundsException("Attempted to add Vertex that is Already In the Set");
    } else {
      this.vertexSet[this.size] = vertex;
      this.indices[vertex.getIndex()] = this.size;
      this.size++;
    }
  }
  /**
   * Inserts all vertices in given array of vertices.
   * @param vertices - array of vertices to be added to set
   */
  public void insert(Vertex[] vertices) {
    for (Vertex vertex : vertices) {
      this.insert(vertex);
    }
  }
  
  /**
   * Removes the given vertex from the VertexSet
   * @param vertex - vertex to be removed from set
   */
  public void remove(Vertex vertex) {
    if (this.isEmpty()) {
      throw new IndexOutOfBoundsException("Attempted to Remove Vertex from Empty Set");
    } else if (!this.contains(vertex)) {
      throw new IndexOutOfBoundsException("Attempted to Remove Vertex not in Set");
    } else {
      int index = this.indices[vertex.getIndex()];
      this.indices[vertex.getIndex()] = -1;
      this.size--;
      if (index < this.size) {
        Vertex lastVertex = this.vertexSet[this.size];
        this.vertexSet[index] = lastVertex;
        this.indices[lastVertex.getIndex()] = index;
      }
    }
  }

  /**
   * Removes a random vertex from the set of vertices.
   * @return - vertex randomly chosen from set
   */
  public Vertex getRand() {
    int randomIndex = (int) Math.floor(Math.random()*this.size);
    return this.vertexSet[randomIndex];
  }
  
  /**
   * Resets the VertexSet to a state that is equivalent to being empty by
   * setting the size to 0 and clearing all entries from the HashMap.
   */
  public void reset() {
    this.size = 0;
  }

  /**
   * Array shuffler for unit testing
   * @param array - array of ints to shuffle randomly
   */
  private static void shuffleArray(int[] array)
  {
      int index, temp;
      Random random = new Random();
      for (int i = array.length - 1; i > 0; i--)
      {
          index = random.nextInt(i + 1);
          temp = array[index];
          array[index] = array[i];
          array[i] = temp;
      }
  }

  /**
   * Unit tests for the data-structure
   * @param args - currently not used
   */
  public static void main(String[] args) {

    // create some dummy vertices
    int n = 30;
    Vertex[] test_vertices = new Vertex[n];
    for (int i=0; i<n; i++) {
      test_vertices[i] = new Vertex(i);
    }

    // create vertex set using these vertices
    VertexSet test_set = new VertexSet(n);
    test_set.insert(test_vertices);

    // Test 1: check if initial size of set is correct
    if (test_set.size == n) {
      System.out.println("Test 1: Passed");
    } else {
      System.out.println("Test 1: Failed");
    }

    // Test 2: remove all vertices and check if size is 0
    int[] removal_sequence = new int[n];
    for (int i=0; i<n; i++) {
      removal_sequence[i] = i;
    }
    shuffleArray(removal_sequence);
    for (int i : removal_sequence) {
      Vertex vertex = test_vertices[i];
      test_set.remove(vertex);
    }
    if (test_set.size == 0) {
      System.out.println("Test 2: Passed");
    } else {
      System.out.println("Test 2: Failed");
    }

    // Test 3: check if there are any elements in the HashMap
    int size = 0;
    for (Vertex vertex : test_vertices) {
      if (test_set.contains(vertex)) {
        size++;
      }
    }
    if (size == 0) {
      System.out.println("Test 3: Passed");
    } else {
      System.out.println(String.format("Test 3: Failed  -  Vertices Left = %s", size));
    }

  }

}

