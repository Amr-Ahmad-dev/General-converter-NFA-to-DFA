NFA to DFA Converter

A C++ console program that reads a Nondeterministic Finite Automaton (NFA) with ε-transitions, converts it into an equivalent Deterministic Finite Automaton (DFA) using subset construction, prints the resulting DFA transition table, and lets you test strings against it.

Features
Supports NFAs with ε (epsilon) transitions
Validates all input (state numbers, alphabet symbols, counts) and reports errors clearly
Builds the DFA with the subset construction algorithm (BFS over sets of NFA states)
Prints a DFA transition table showing which NFA states each DFA state represents, plus start and final markers
Tests any number of input strings, including the empty string
Requirements
A C++ compiler with C++11 support or newer (g++, clang++, MSVC)
No external libraries; only the C++ standard library is used
Build and run
bash
g++ -std=c++11 -o nfa2dfa main.cpp
./nfa2dfa

On Windows, run nfa2dfa.exe instead.

Input format

The program asks for the following, in this order:

Prompt	Meaning
Number of states	NFA states are numbered 0 to n-1
Alphabet size, then symbols	Single characters separated by spaces or newlines
Initial state	One state number
Number of final states, then the states	Accepting states
Number of transitions	How many transition lines follow
Transitions	One per line: source symbol destination

Rules:

Use eps (or e) as the symbol for an ε-transition.
The characters # and e cannot be used in the alphabet, because they are reserved (e for ε, # for the empty string when testing).
Every non-ε transition symbol must belong to the alphabet.
Duplicate alphabet symbols are rejected.
Example

NFA: two states, alphabet {a}, start 0, final 1, with transitions 0 -a-> 1 and 1 -ε-> 0.

Input

2
1
a
0
1
1
2
0 a 1
1 eps 0
3
a
aa
#

Output (abridged)

========== DFA TRANSITION TABLE ==========
DFA State   a    Type
D0 {0}      D1   Start
D1 {0,1}    D1   Final

DFA Final States: D1

Input: a
Result: ACCEPTED

Input: aa
Result: ACCEPTED

Input: 
Result: REJECTED

This DFA accepts a⁺ (one or more a).

How it works
Data structures

The data is split into two independent groups. The NFA side is filled once and only read afterwards. The DFA side is built by the conversion.

NFA side

Variable	Purpose
n	Number of NFA states
startState	NFA start state
alphabet	Input symbols, in a fixed order that defines the table columns
finalStates	NFA accepting states
transitions	transitions[state][symbol] = set of destination states
epsilonTransitions	epsilonTransitions[state] = states reachable by ε

DFA side

Variable	Purpose
dfaStates	DFA state ID → the set of NFA states it represents
stateIDs	Reverse lookup: set of NFA states → DFA state ID (prevents duplicates)
dfaTransitions	dfaTransitions[state][column] = next DFA state
dfaFinalStates	DFA accepting states

dfaStates and dfaTransitions are parallel: index i in both describes the same DFA state.

Algorithm
epsilonClosure(S) returns every state reachable from S using only ε-moves (BFS with a queue).
move(S, a) returns every state reachable from any state in S by reading symbol a.
Subset construction (convertToDFA):
D0 = epsilonClosure({startState})
queue = [D0]

while queue is not empty:
    X = queue.pop()
    for each symbol a in alphabet:
        next = epsilonClosure(move(X, a))
        if next is a new set:
            assign it a new DFA ID and push it to the queue
        record the transition X --a--> ID(next)

a DFA state is final if it contains at least one NFA final state
testString starts at D0, follows dfaTransitions one character at a time, and accepts if it ends in a DFA final state. A character outside the alphabet causes rejection.
Program flow
main
 ├─ inputNFA()       read and validate the NFA
 ├─ convertToDFA()   subset construction
 ├─ displayDFA()     print the DFA table
 └─ testString()     run for each user-supplied string
Notes
The empty set {} may appear as a DFA state. It is the dead (trap) state, so the resulting DFA is complete.
The DFA is not minimized, so it may contain more states than necessary.
The code uses invalid_argument and exception; if your compiler complains, add #include <stdexcept>.
The number of DFA states can grow up to 2^n in the worst case.
Possible improvements
DFA minimization
Reading the NFA from a file instead of the console
Exporting the DFA as a Graphviz .dot file for visualization
Passing sets by const& to avoid unnecessary copies
