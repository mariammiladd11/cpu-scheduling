#ifndef SCHEDULING_H
#define SCHEDULING_H

#include <iostream>
#include <vector>
#include <string>
using namespace std;

struct Process {
    char name;
    int arrival;
    int service;
    int priority;
    int remaining;
    int finish;
    int firstStart;
};

struct AlgorithmSpec {
    int id;
    int quantum;
};

struct InputData {
    string mode;
    vector<AlgorithmSpec> algorithms;
    int lastInstant;
    vector<Process> processes;
};

struct ScheduleResult {
    vector<int> running;
    vector<vector<bool>> ready;
    vector<int> finish;
    vector<int> firstStart;
};

ScheduleResult simulateAlgorithm(
    const vector<Process>& processes,
    int algorithm,
    int quantum,
    int lastInstant
);

void printTrace(
    const vector<Process>& processes,
    const ScheduleResult& result,
    int lastInstant,
    int algorithm,
    int quantum
);

void printStats(
    const vector<Process>& processes,
    const ScheduleResult& result,
    int algorithm,
    int quantum
);

#endif
