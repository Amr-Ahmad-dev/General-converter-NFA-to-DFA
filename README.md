<div align="center">

# 🔀 NFA → DFA Converter

**Turn a nondeterministic automaton into a deterministic one, right from your terminal.**

![C++](https://img.shields.io/badge/C%2B%2B-11%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Algorithm](https://img.shields.io/badge/Algorithm-Subset%20Construction-8A2BE2?style=for-the-badge)
![Dependencies](https://img.shields.io/badge/Dependencies-None-2ea44f?style=for-the-badge)
![Interface](https://img.shields.io/badge/Interface-Console-lightgrey?style=for-the-badge)

[Features](#-features) •
[Quick Start](#-quick-start) •
[Input Format](#-input-format) •
[Example](#-example) •
[How It Works](#-how-it-works) •
[Roadmap](#-roadmap)

</div>

---

## 📖 About

This program reads a **Nondeterministic Finite Automaton (NFA)** that may contain **ε-transitions**, converts it into an equivalent **Deterministic Finite Automaton (DFA)** using the **subset construction** algorithm, prints the resulting transition table, and lets you test any number of strings against the DFA.

## ✨ Features

| | Feature |
|---|---|
| 🔁 | Full support for **ε (epsilon) transitions** |
| 🧮 | **Subset construction** implemented with BFS over sets of NFA states |
| 🛡️ | Strict **input validation** with clear error messages |
| 📊 | Readable **DFA transition table** with start and final markers |
| 🧪 | **String testing**, including the empty string |
| 📦 | Single file, standard library only |

## 🚀 Quick Start

**Requirements:** any C++ compiler with C++11 support or newer (g++, clang++, MSVC).

```bash
# Compile
g++ -std=c++11 -o nfa2dfa main.cpp

# Run
./nfa2dfa          # on Windows: nfa2dfa.exe
```

## 📝 Input Format

The program prompts for the following, in order:

| Step | Prompt | Meaning |
|:---:|---|---|
| 1 | Number of states | NFA states are numbered `0` to `n-1` |
| 2 | Alphabet size, then symbols | Single characters |
| 3 | Initial state | One state number |
| 4 | Number of final states, then the states | Accepting states |
| 5 | Number of transitions | How many transition lines follow |
| 6 | Transitions | One per line: `source symbol destination` |

> [!IMPORTANT]
> - Write `eps` (or `e`) for an ε-transition.
> - The characters `#` and `e` are **reserved** and cannot be in the alphabet (`e` stands for ε, `#` stands for the empty string when testing).
> - Every non-ε symbol must belong to the alphabet, and duplicates are rejected.

## 🎯 Example

**NFA:** 2 states, alphabet `{a}`, start `0`, final `1`, transitions `0 -a-> 1` and `1 -ε-> 0`.

<details open>
<summary><b>⌨️ Input</b></summary>

```text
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
```

</details>

<details open>
<summary><b>🖥️ Output (abridged)</b></summary>

```text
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
```

</details>

**Resulting DFA** (accepts `a⁺`, one or more `a`):

```mermaid
stateDiagram-v2
    direction LR
    [*] --> D0
    D0 --> D1: a
    D1 --> D1: a
    D1 --> [*]
```

## ⚙️ How It Works

### Program flow

```mermaid
flowchart LR
    A[inputNFA<br/>read and validate] --> B[convertToDFA<br/>subset construction]
    B --> C[displayDFA<br/>print table]
    C --> D[testString<br/>run test inputs]
```

### The algorithm

1. **`epsilonClosure(S)`** returns every state reachable from `S` using only ε-moves (BFS with a queue).
2. **`move(S, a)`** returns every state reachable from any state in `S` by reading symbol `a`.
3. **`convertToDFA()`** repeats this until no new DFA states appear:

```text
D0 = epsilonClosure({startState})
queue = [D0]

while queue is not empty:
    X = queue.pop()
    for each symbol a in alphabet:
        next = epsilonClosure(move(X, a))
        if next is a new set:
            give it a new DFA ID and push it to the queue
        record transition X --a--> ID(next)

A DFA state is final if it contains at least one NFA final state.
```

4. **`testString()`** starts at `D0`, follows the table one character at a time, and accepts if it ends in a DFA final state. A character outside the alphabet causes rejection.

### Data structures

The data is split into two independent groups: the **NFA side** is filled once and only read afterwards, and the **DFA side** is built by the conversion.

<details>
<summary><b>🧩 NFA side</b></summary>

| Variable | Purpose |
|---|---|
| `n` | Number of NFA states |
| `startState` | NFA start state |
| `alphabet` | Input symbols; their order defines the table columns |
| `finalStates` | NFA accepting states |
| `transitions` | `transitions[state][symbol]` = set of destination states |
| `epsilonTransitions` | `epsilonTransitions[state]` = states reachable by ε |

</details>

<details>
<summary><b>🧱 DFA side</b></summary>

| Variable | Purpose |
|---|---|
| `dfaStates` | DFA state ID → the set of NFA states it represents |
| `stateIDs` | Reverse lookup: set of NFA states → DFA state ID (prevents duplicates) |
| `dfaTransitions` | `dfaTransitions[state][column]` = next DFA state |
| `dfaFinalStates` | DFA accepting states |

`dfaStates` and `dfaTransitions` are **parallel**: index `i` in both describes the same DFA state.

</details>

## 📌 Notes

- The empty set `{}` may appear as a DFA state. It is the **dead (trap) state**, which makes the DFA complete.
- The DFA is **not minimized**, so it may have more states than strictly necessary.
- In the worst case the DFA can have up to **2ⁿ** states.
- If your compiler complains about `invalid_argument` or `exception`, add `#include <stdexcept>`.

## 🗺️ Roadmap

- [ ] DFA minimization
- [ ] Read the NFA from a file instead of the console
- [ ] Export the DFA as a Graphviz `.dot` file
- [ ] Pass sets by `const&` to avoid unnecessary copies

---

<div align="center">

⭐ If this project helped you understand automata, consider giving it a star.

</div>
