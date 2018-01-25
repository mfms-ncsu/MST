#! /usr/bin/env python

## check-algorithms.py - makes sure that a list of algorithms produce the same
# results on a variety of inputs.
#
# @author Matt Stallmann, 2010/07/29

import os
import sys
import subprocess

def usage_message(program):
    print "Usage %s alg_1 alg_2 ..." % (program)
    print "  where alg_1 alg_2 ... is a list of 2 or more executables"

def execute( command ):
    failed = os.system( command )
    if failed:
        print "*** Command failed: %s" % command
    return failed

if len( sys.argv ) < 3:
    usage_message( sys.argv[0] )
    sys.exit(1)

#algorithms = [ "../src-yu/kruskal", "../src-yu/prim", "../src-yu/ct", "../src-yu/pprim", "../src/kruskal-old" ]
algorithms = sys.argv[1:]

small_inputs = [ (10, 20), (15,30), (20, 50) ]
large_inputs = [ (10000, 80000), (10000, 1000000), (20000, 160000) ]

# Note (10000, 80000) has an MST edge as the last edge of the input and was
# able to catch an obscure bug

all_inputs = small_inputs + large_inputs

input_file = "/tmp/input"
previous_output = "/tmp/previous_output"
current_output = "/tmp/current_output"
report_file = "/tmp/report_file"

list_of_differences = []
for pair in all_inputs:
    vertices = pair[0]
    edges = pair[1]
    print "checking algorithms on %d vertices and %d edges" % (vertices, edges)
    for type in [ "random", "geometric" ]:
        command =  "../src/nextgen %s %d %d %d %s" % (type, vertices, edges, 1, input_file)
        execute( command )
        command = "%s %s %s %s" % (algorithms[0], input_file, previous_output, report_file)
        execute( command )
        for i in range ( 1, len(algorithms) ):
            print "comparing %s with %s" % (algorithms[i-1], algorithms[i])
            command = "%s %s %s %s" % (algorithms[i], input_file, current_output, report_file)
            execute( command )
#            command =  "../scripts/compare-weights %s %s" % (previous_output, current_output)
            differences = subprocess.call( [ "../scripts/compare-weights-silent", previous_output, current_output ] )
            print differences
            if differences:
                list_of_differences += [ ( algorithms[i-1], algorithms[i], type, vertices, edges ) ]
                print "length of difference list = %d" % len(list_of_differences)
            os.system( "cp %s %s" % ( current_output, previous_output ) )          

if list_of_differences == []:
    print "$$$ Success: No differences found"
for difference in list_of_differences:
    difference_string = "%s <-> %s: %s, %d, %d" % difference
    print "difference: " + difference_string

#  [Last modified: 2018 01 25 at 17:04:28 GMT]
