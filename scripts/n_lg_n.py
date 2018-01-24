#! /usr/bin/env python

## Runs experiments for graphs with number of edges = c n lg n, where c is
## determined by the initial number of vertices and edges.
## @author Matt Stallmann 2010/03/15
## $Id: n_lg_n.py 69 2010-03-16 20:11:04Z mfms $

def usage_message():
    print "Usage n_lg_n vertices edges iterations trials_per_iteration"
    print "  where vertices/edges are the initial number of vertices/edges"
    print "        iterations is the number of times # of vertices is doubled"
    print "        trials_per_iteration is the number of random trials per"
    print "         iteration"

algorithms = [ "dCT", "dPrim", "dPPrim" ]
bin_directory = "../src/"

# for now, this is hardwired to do just a single run and report the value of c

import math
import sys
import os

if len( sys.argv ) != 5:        # Note: program name included
    usage_message();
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
        for seed in range( 1, trials ):
            args = " %d %d %d " % ( vertices, edges, seed );
            command = bin_directory + algorithm + args;
            print "      $ running ... " + command
            failed = os.system( command );
            if failed:
                print "Command %s resulted in an error" % ( command );
                sys.exit();
    vertices *= 2;
    lg_n = lg_n + 1;
    edges = int( vertices * lg_n );
