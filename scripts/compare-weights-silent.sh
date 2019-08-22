#! /bin/bash

## compare-weights-silent - Compares two minimum spanning trees in .gph format
## (actually any two weighted graphs) to see if the list of weights differ;
## no output is produced if they differ
## @author Matt Stallmann, 2010/07/15
## $Id: compare-weights-silent 234 2010-08-02 20:43:05Z mfms $

function usage {
    echo "Usage: compare-weights graph1.gph graph2.gph"
    echo " where graph1.gph and graph2.gph are two weighted graphs in gph format "
}

if [ $# -ne 2 ]; then
    usage
    exit 1
fi

graph1=$1
graph2=$2

tmp1=/tmp/tmp1_$$
tmp2=/tmp/tmp2_$$

# remove comments and keep the 4th column (weights) only; then sort them
sed '/^[c]/d' $graph1 | awk '{print $4}' | sort -n > $tmp1
sed '/^[c]/d' $graph2 | awk '{print $4}' | sort -n > $tmp2

if diff $tmp1 $tmp2 > /dev/null; then
    echo "The weights in the graphs are the same"
    exit 0
else
    echo "*** The weights in the graphs are different"
    exit 1
fi

#  [Last modified: 2010 08 02 at 17:08:24 GMT]
