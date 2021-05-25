/**
 * This is a simple class used for returning the various
 * details desired from the MST algorithms.
 */
public class MSTResults {
	
	// The weight of the minimum spanning tree.
	private long weight;
	// The number of comparisons needed to find the minimum
	// spanning tree.
	private long comparisons;
	// The runtime of the algorithm.
	private double runtime;
	
	/**
	 * Defines a default constructor.
	 */
	public MSTResults() {
		this( 0, 0, 0 );
	}
	
	/**
	 * Returns an object with the given weight and number
	 * of comparisons.
	 * @param w - The weight of the minimum spanning tree.
	 * @param c - The number of comparisons needed to find
	 *            the minimum spanning tree.
	 * @param r - The runtime of the algorithm.
	 */
	public MSTResults( long w, long c, double r ) {
		this.weight = w;
		this.comparisons = c;
		this.runtime = r;
	}
	
	/**
	 * @return the weight
	 */
	public long getWeight() {
		return weight;
	}

	/**
	 * @param weight the weight to set
	 */
	public void setWeight(long weight) {
		this.weight = weight;
	}

	/**
	 * @return the comparisons
	 */
	public long getComparisons() {
		return comparisons;
	}

	/**
	 * @param comparisons the comparisons to set
	 */
	public void setComparisons(long comparisons) {
		this.comparisons = comparisons;
	}

	/**
	 * @return the runtime
	 */
	public double getRuntime() {
		return runtime;
	}

	/**
	 * @param runtime the runtime to set
	 */
	public void setRuntime(double runtime) {
		this.runtime = runtime;
	}
	
	/**
     * Method for printing the runtime and number of comparisons to standard error.
     */
    public void printStats() {

        // print MST weight
        System.out.println(String.format("%-16s %,d", "Minimum Weight", this.weight));
 
        // print runtime
        System.err.println(String.format("%-16s %,.1f", "Runtime", Math.max(.1,this.runtime)));
   
        // print comparisons
        System.err.println(String.format("%-16s %,d", "Comparisons", this.comparisons));

    }

}
