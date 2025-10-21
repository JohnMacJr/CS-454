#include <iostream>
#include <vector>
#include <string>
#include <set>
#include <numeric>
#include <cmath>
#include <bits/stdc++.h>

//NOTE: will only work up to test case n=62 or something
using i28 = __int128_t;

//helper function to print i128
std::ostream& operator<<(std::ostream& os, __int128_t value) {
    if (value == 0) return os << "0";
    std::string s = "";
    bool neg = value < 0;
    if (neg) value = -value;
    while (value > 0) {
        s += (value %10) + '0';
        value /= 10;
    }
    if (neg) s+= "-";
    std::reverse(s.begin(), s.end());
    return os << s;
}

const int ALPHABET_SIZE = 4;
const int MEMORY_LENGTH= 5; //Last 5 chars in DFA

const std::vector<char> ALPHABET = {'a', 'b', 'c', 'd'};

const int NUM_STATES = 1365;
const int FAIL_STATE = 1365;
const int NUM_TOTAL_STATES = 1366;

int stringToState(const std::string& buffer) {
    if (buffer.empty()) return 0;

    int offset = 0;

    for (int i = 1; i < buffer.length(); i++) {
        offset += static_cast<int>(pow(ALPHABET_SIZE, i));
    }
    offset += 1;

    int val = 0;
    for (char c : buffer) {
        val = val * ALPHABET_SIZE + (c - 'a');
    }

    return offset + val;
}

std::string stateToString(int state_id) {
    if (state_id == 0) return "";

    int len = 1;
    int states_at_len = ALPHABET_SIZE;
    int prev_states = 1;

    while (state_id >= prev_states + states_at_len) {
        prev_states += states_at_len;
        len++;
        states_at_len *= ALPHABET_SIZE;
    }

    int val = state_id - prev_states;

    std::string s(len, 'a');

    for (int i = len - 1; i >= 0; i--) {
        s[i] = static_cast<char>('a' + (val % ALPHABET_SIZE));
        val /= ALPHABET_SIZE;
    }
    return s;
}

// builds a transition table for the DFA
std::vector<std::vector<int>> dfa_builder() {
    std::vector<std::vector<int>> dfa(NUM_TOTAL_STATES, std::vector<int>(ALPHABET_SIZE));

    for (int state = 0; state < NUM_STATES; state++) {
        std::string buffer = stateToString(state);

        for (int char_id = 0; char_id < ALPHABET_SIZE; char_id++) {
            char next_char = 'a' + char_id;
            std::string next_buffer = buffer + next_char;
            int next_state;

            if (next_buffer.length() < MEMORY_LENGTH + 1) {
                next_state = stringToState(next_buffer);
            } else {
                std::set<char> unique_chars(next_buffer.begin(), next_buffer.end());
                if (unique_chars.size() == ALPHABET_SIZE) {
                    next_state = stringToState(next_buffer.substr(1));
                } else {
                    next_state = FAIL_STATE;
                }
            }
            dfa[state][char_id] = next_state;
        }
    }

    for (int char_id = 0; char_id < ALPHABET_SIZE; char_id++) {
        dfa[FAIL_STATE][char_id] = FAIL_STATE;
    }

    return dfa;
}

// counts the number of void strings of length n
i28 problem1(int n, const std::vector<std::vector<int>>& dfa) {
    std::vector<i28> prev_count(NUM_TOTAL_STATES, 0);
    std::vector<i28> next_count(NUM_TOTAL_STATES, 0);

    prev_count[0] = 1;

    for (int i = 0; i < n; i ++) {
        std::fill(next_count.begin(), next_count.end(), 0);
        for (int state = 0; state < NUM_TOTAL_STATES; state++) {
            if (prev_count[state] > 0) {
                for (int char_id = 0; char_id < ALPHABET_SIZE; char_id++) {
                    int next_state = dfa[state][char_id];
                    next_count[next_state] += prev_count[state];
                }
            }
        }
        prev_count = next_count;
    }

    i28 result = 0;
    for (int i = 0; i < FAIL_STATE; i++) {
        result += prev_count[i];
    }
    return result;
}

int main() {
    auto dfa = dfa_builder();

    int choice = 0;

    while (true) {
        std::cout << "1. Problem 1\n";
        std::cout << "2. Problem 2\n";
        std::cout << "3. option 3\n";
        std::cout << "4. TERMINATE\n";
        std::cin >> choice;

        if (choice == 1) {
            int n;
            std::cout << "Enter string length (n): ";
            std::cin >> n;

            if (n >= 0) {
                i28 result = problem1(n, dfa);
                std::cout << "Valid strings of length " << n << ": " << result << std::endl;
            } else {
                std::cout << "Invalid string length" << std::endl;
            }
        } else if (choice == 4) {
            std::cout << "Terminating..." << std::endl;
            break;
        }
    }
    return 0;
}