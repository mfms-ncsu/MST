#! /usr/bin/env python3

## complete-d_ary-tree.py - prints a gph formatted complete d-ary tree of a given height

import sys

def usage(program_name):
    print("Usage: %s d h" % program_name)
    print(" d = degree of each node (actually d+1 for interior nodes other than the root)")
    print(" h = height of the tree")
    print("  so %s 2 2 will print a 7-node binary tree with 3 levels" % program_name)
    print("  having 1, 2, and 4 nodes, respectively.")

def print_comment(d, height):
    print("c a complete %d-ary tree of height %d, nodes numbered in preorder" % (d, height))

# @return a tuple consisting of
#   - the number of the last node in a complete d-ary tree of height h
#   - a list of the form [(v_1, w_1), ... , (v_k, w_k)]
# node numbers start at first_node_number
def generate_tree(d, height, first_node_number):
    tree = []
    last_node_number = first_node_number
    if height > 0:
        for child in range(d):
            child_id = last_node_number + 1
            tree.append((first_node_number, child_id))
            last_node_number, subtree = generate_tree(d, height - 1, child_id)
            tree.extend(subtree)
    return last_node_number, tree
    
def print_tree(number_of_nodes, tree):
    print("g", number_of_nodes, number_of_nodes - 1)
    for edge in tree:
        print("e %d %d" % edge)

def main():
    if len(sys.argv) != 3:
        usage(sys.argv[0])
        exit()
    d = int(sys.argv[1])
    height = int(sys.argv[2])
    number_of_nodes, tree = generate_tree(d, height, 1)
    print_comment(d, height)
    print_tree(number_of_nodes, tree)

main()

#  [Last modified: 2018 02 02 at 20:55:10 GMT]
