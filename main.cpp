#include "scheduling.h"
#include <sstream>
#include <limits>
#include <cctype>

string trim(string s) {
    while (!s.empty() && isspace(s.front()))
        s.erase(s.begin());

    while (!s.empty() && isspace(s.back()))
        s.pop_back();

    return s;
}

vector<string> split(string s, char delimiter) {
    vector<string> parts;
    string part;
    stringstream ss(s);

    while (getline(ss, part, delimiter))
        parts.push_back(trim(part));

    return parts;
}

int main() {
    InputData input;
    string line;

    getline(cin, input.mode);
    input.mode = trim(input.mode);

    getline(cin, line);

    vector<string> algorithmList = split(line, ',');

    for (string item : algorithmList) {
        vector<string> parts = split(item, '-');

        AlgorithmSpec spec;
        spec.id = stoi(parts[0]);
        spec.quantum = (parts.size() > 1) ? stoi(parts[1]) : 1;

        input.algorithms.push_back(spec);
    }

    cin >> input.lastInstant;

    int numberOfProcesses;
    cin >> numberOfProcesses;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    for (int i = 0; i < numberOfProcesses; i++) {
        getline(cin, line);
        if (trim(line).empty()) { i--; continue; }

        vector<string> parts = split(line, ',');

        Process p;
        p.name = parts[0][0];
        p.arrival = stoi(parts[1]);

        int thirdValue = stoi(parts[2]);

        p.service = thirdValue;
        p.priority = thirdValue;
        p.remaining = p.service;
        p.finish = -1;
        p.firstStart = -1;

        input.processes.push_back(p);
    }

    for (const auto& algorithm : input.algorithms) {
        ScheduleResult result = simulateAlgorithm(
            input.processes,
            algorithm.id,
            algorithm.quantum,
            input.lastInstant
        );

        if (input.mode == "trace") {
            printTrace(
                input.processes,
                result,
                input.lastInstant,
                algorithm.id,
                algorithm.quantum
            );
        } else if (input.mode == "stats") {
            printStats(
                input.processes,
                result,
                algorithm.id,
                algorithm.quantum
            );
        }
    }

    return 0;
}
