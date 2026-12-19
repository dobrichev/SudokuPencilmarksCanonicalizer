# Sudoku Pencilmarks Canonicalizer
Any Sudoku puzzle doesn't change its essential properties if any combination of the Validity Preserving Transformations (VPT) is applied. VPT are transposition, any permutation of the bands, stacks, rows within a band, columns within a stack, and re-labeling.

This tool provides efficient code for finding a canonical representation of pencilmarks (allowed candidates for each cell).

It extends https://github.com/dobrichev/sudoku-minlexing-tool which only works with 81 characters for givens.

If pencilmarks for puzzle A by applying VPT can be transformed to pencilmarks for puzzle B, then both A and B can be transformed to their common canonical representation C, which the tool is designed to find. 

The C++ code is encapsulated in a library and includes examples for calling from C++ and from PHP.

Input format is a line of 729 characters, consisting of sequences of 123456789 for each of the 81 cells, with eliminated candidates replaced with '.' or '0'.

Output format is the same.
