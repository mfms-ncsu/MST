#! /usr/bin/env python

## Runs experiments for graphs with number of edges = c n lg n, where c is
## determined by the initial number of vertices and edges.
## The number of *edges* is doubled each iteration.
##
## @author Matt Stallmann 2010/03/19
## $Id: n_lg_n_by_edges.py 71 2010-03-22 20:39:01Z mfms $

def usage_message(program):
    print "Usage %s vertices edges iterations trials_per_iteration" % (program)
    print "  where vertices/edges are the initial number of vertices/edges"
    print "        iterations is the number of times # of vertices is doubled"
    print "        trials_per_iteration is the number of random trials per"
    print "         iteration"

algorithms = [ "dCT", "dPrim", "dPPrim", "dKruskal" ]
bin_directory = "../src/"

import math
import sys
import os

# returns a value of n such that n lg n approximately = target and n is an
# integer in the interval [lb,ub]; if no such n exists either lb or ub is
# returned, depending of whether the correct n is < lb or > ub.
def solve_for_n( target, lb, ub ):
    while ub - lb > 1:
        mid = (ub + lb) / 2;
        n_lg_n = mid * math.log(mid) / math.log(2);
        if n_lg_n > target:
            ub = mid;
        else:
            lb = mid;
    return mid;

# main program starts here
if len( sys.argv ) != 5:        # Note: program name included
    usage_message(sys.argv[0]);
    sys.exit();

vertices = int (sys.argv[1] );
edges = int( sys.argv[2] );
iterations = int( sys.argv[3] );
trials = int( sys.argv[4] );

lg_n = math.log( vertices ) / math.log( 2 );
n_lg_n = vertices * lg_n;
c = edges / n_lg_n;
print "m = c n lg n, with c = %5.2f, start with %d vertices, %d edges" % (c, vertices, edges);

for i in range( iterations ):
    print '\n--- New iteration, vertices = %15d, edges = %15d' % (vertices, edges);
    for algorithm in algorithms:
        print "\n  :: algorithm = " + algorithm;
        for seed in range( 1, trials + 1 ):
            args = " %d %d %d " % ( vertices, edges, seed );
            command = bin_directory + algorithm + args;
            print "      $ running ... " + command
            failed = os.system( command );
            if failed:
                print "Command %s resulted in an error" % ( command );
                sys.exit();
    edges *= 2;
    vertices = solve_for_n( edges / c, vertices, int( edges / c ) );
