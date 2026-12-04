#include <iostream>
#include <vector>
#include <set>
#include <map>
#include <queue>
#include <string>
#include <algorithm>

using namespace std;

class Automaton {

private:

    int n;
    int startState;

    vector<char> alphabet;

    set<int> finalStates;

    // NFA transitions:
    // state -> symbol -> set of destination states
    vector<map<char, set<int>>> transitions;

    // Epsilon transitions
    vector<set<int>> epsilonTransitions;

    // DFA representation
    vector<set<int>> dfaStates;

    vector<vector<int>> dfaTransitions;

    set<int> dfaFinalStates;

    map<set<int>, int> stateIDs;

    // Calculate epsilon closure
    set<int> epsilonClosure(set<int> states) {

        queue<int> q;

        for (int state : states) {
            q.push(state);
        }

        while (!q.empty()) {

            int current = q.front();
            q.pop();

            for (int next : epsilonTransitions[current]) {

                if (states.insert(next).second) {
                    q.push(next);
                }
            }
        }

        return states;
    }

    // Calculate transitions for an NFA state set
    set<int> move(set<int> states, char symbol) {

        set<int> result;

        for (int state : states) {

            if (transitions[state].count(symbol)) {

                const auto& destinations =
                    transitions[state][symbol];

                result.insert(destinations.begin(),
                              destinations.end());
            }
        }

        return result;
    }

    // Check whether a DFA state is accepting
    bool isFinal(set<int> states) {

        for (int state : states) {

            if (finalStates.count(state)) {
                return true;
            }
        }

        return false;
    }

    // Display a set of states
    void displayState(set<int> states) {

        cout << "{";

        bool first = true;

        for (int state : states) {

            if (!first) cout << ",";

            cout << state;
            first = false;
        }

        cout << "}";
    }

public:

    // Read NFA information
    void inputNFA() {

        cout << "\n========== NFA INPUT ==========\n";

        cout << "Enter number of states: ";
        cin >> n;

        if (n <= 0) {
            throw invalid_argument("Number of states must be positive.");
        }

        transitions.resize(n);
        epsilonTransitions.resize(n);

        int alphabetSize;

        cout << "Enter alphabet size: ";
        cin >> alphabetSize;

        if (alphabetSize <= 0) {
            throw invalid_argument("Alphabet cannot be empty.");
        }

        cout << "Enter alphabet symbols:\n";

        set<char> uniqueSymbols;

        for (int i = 0; i < alphabetSize; i++) {

            char symbol;
            cin >> symbol;

            if (symbol == '#' || symbol == 'e') {
                throw invalid_argument(
                    "Symbols '#' and 'e' are reserved for epsilon."
                );
            }

            if (!uniqueSymbols.insert(symbol).second) {
                throw invalid_argument("Duplicate alphabet symbol.");
            }

            alphabet.push_back(symbol);
        }

        cout << "Enter initial state (0 to "
             << n - 1 << "): ";

        cin >> startState;

        if (startState < 0 || startState >= n) {
            throw invalid_argument("Invalid initial state.");
        }

        int finalCount;

        cout << "Enter number of final states: ";
        cin >> finalCount;

        if (finalCount < 0 || finalCount > n) {
            throw invalid_argument("Invalid number of final states.");
        }

        cout << "Enter final states:\n";

        for (int i = 0; i < finalCount; i++) {

            int state;
            cin >> state;

            if (state < 0 || state >= n) {
                throw invalid_argument("Invalid final state.");
            }

            finalStates.insert(state);
        }

        int transitionCount;

        cout << "Enter number of transitions: ";
        cin >> transitionCount;

        if (transitionCount < 0) {
            throw invalid_argument("Invalid transition count.");
        }

        cout << "\nEnter transitions in this format:\n";
        cout << "Source Symbol Destination\n";
        cout << "Use 'eps' for epsilon transitions.\n\n";

        for (int i = 0; i < transitionCount; i++) {

            int source, destination;
            string symbol;

            cin >> source >> symbol >> destination;

            if (source < 0 || source >= n ||
                destination < 0 || destination >= n) {

                throw invalid_argument("Invalid transition state.");
            }

            if (symbol == "eps" || symbol == "e") {

                epsilonTransitions[source].insert(destination);

            }
            else {

                if (symbol.size() != 1 ||
                    !uniqueSymbols.count(symbol[0])) {

                    throw invalid_argument(
                        "Transition symbol is not in the alphabet."
                    );
                }

                transitions[source][symbol[0]]
                    .insert(destination);
            }
        }
    }

    // Convert NFA into DFA using subset construction
    void convertToDFA() {

        cout << "\n========== NFA TO DFA CONVERSION ==========\n";

        set<int> initialSet = {startState};

        initialSet = epsilonClosure(initialSet);

        queue<int> q;

        dfaStates.push_back(initialSet);

        stateIDs[initialSet] = 0;

        q.push(0);

        while (!q.empty()) {

            int currentID = q.front();
            q.pop();

            set<int> currentSet = dfaStates[currentID];

            vector<int> row;

            for (char symbol : alphabet) {

                set<int> nextSet = move(currentSet, symbol);

                nextSet = epsilonClosure(nextSet);

                if (!stateIDs.count(nextSet)) {

                    int newID = dfaStates.size();

                    stateIDs[nextSet] = newID;

                    dfaStates.push_back(nextSet);

                    q.push(newID);
                }

                int destinationID = stateIDs[nextSet];

                row.push_back(destinationID);
            }

            dfaTransitions.push_back(row);
        }

        // Identify DFA accepting states
        for (int i = 0; i < dfaStates.size(); i++) {

            if (isFinal(dfaStates[i])) {
                dfaFinalStates.insert(i);
            }
        }

        cout << "Conversion completed successfully!\n";

        cout << "Total DFA states: "
             << dfaStates.size() << endl;
    }

    // Display generated DFA
    void displayDFA() {

        cout << "\n========== DFA TRANSITION TABLE ==========\n";

        cout << "DFA State\t";

        for (char symbol : alphabet) {
            cout << symbol << "\t";
        }

        cout << "Type\n";

        for (int i = 0; i < dfaStates.size(); i++) {

            cout << "D" << i << " ";

            displayState(dfaStates[i]);

            cout << "\t";

            for (int destination : dfaTransitions[i]) {

                cout << "D" << destination << "\t";
            }

            if (i == 0) {
                cout << "Start ";
            }

            if (dfaFinalStates.count(i)) {
                cout << "Final";
            }

            cout << endl;
        }

        cout << "\nDFA Final States: ";

        for (int state : dfaFinalStates) {
            cout << "D" << state << " ";
        }

        cout << endl;
    }

    // Test an input string against the DFA
    void testString(string input) {

        int currentState = 0;

        bool valid = true;

        for (char symbol : input) {

            auto it = find(
                alphabet.begin(),
                alphabet.end(),
                symbol
            );

            if (it == alphabet.end()) {

                valid = false;
                break;
            }

            int column = distance(alphabet.begin(), it);

            currentState =
                dfaTransitions[currentState][column];
        }

        cout << "\nInput: " << input;

        if (valid && dfaFinalStates.count(currentState)) {

            cout << "\nResult: ACCEPTED";

        }
        else {

            cout << "\nResult: REJECTED";
        }

        cout << endl;
    }
};

int main() {

    try {

        Automaton automaton;

        // Step 1: Read NFA
        automaton.inputNFA();

        // Step 2: Convert NFA into DFA
        automaton.convertToDFA();

        // Step 3: Display DFA
        automaton.displayDFA();

        // Step 4: Test input strings
        cout << "\n========== STRING VALIDATION ==========\n";

        int numberOfStrings;

        cout << "How many strings do you want to test? ";
        cin >> numberOfStrings;

        for (int i = 0; i < numberOfStrings; i++) {

            string input;

            cout << "\nEnter string #" << i + 1
                 << " (use # for empty string): ";

            cin >> input;

            if (input == "#") {
                input = "";
            }

            automaton.testString(input);
        }

    }

    catch (const exception& e) {

        cerr << "\nError: " << e.what() << endl;

        return 1;
    }

    return 0;
}