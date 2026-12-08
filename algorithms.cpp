#include "scheduling.h"
#include <algorithm>
#include <queue>
#include <deque>

static void markReady(const vector<Process>& p, const vector<int>& remaining,
                      ScheduleResult& r, int t, int current) {
    for (int i = 0; i < (int)p.size(); i++)
        if (i != current && remaining[i] > 0 && p[i].arrival <= t)
            r.ready[i][t] = true;
}

static bool runOneTick(vector<int>& remaining, ScheduleResult& r, int t, int cur) {
    r.running[t] = cur;
    if (r.firstStart[cur] == -1) r.firstStart[cur] = t;
    remaining[cur]--;
    if (remaining[cur] == 0) {
        r.finish[cur] = t + 1;
        return true;
    }
    return false;
}

static void nonPreemptive(const vector<Process>& p, int algorithm,
                          vector<int>& remaining, ScheduleResult& r, int last) {
    int n = p.size();
    int current = -1;
    for (int t = 0; t < last; t++) {
        if (current == -1) {
            double bestValue = 0;
            for (int i = 0; i < n; i++) {
                if (remaining[i] <= 0 || p[i].arrival > t) continue;
                double value;
                if (algorithm == 1) value = p[i].arrival;
                else if (algorithm == 3) value = p[i].service;
                else {
                    double waiting = t - p[i].arrival;
                    value = -((waiting + p[i].service) / p[i].service);
                }
                if (current == -1 || value < bestValue) {
                    current = i;
                    bestValue = value;
                }
            }
        }
        markReady(p, remaining, r, t, current);
        if (current != -1 && runOneTick(remaining, r, t, current))
            current = -1;
    }
}

static void srt(const vector<Process>& p, vector<int>& remaining,
                ScheduleResult& r, int last) {
    int n = p.size();
    for (int t = 0; t < last; t++) {
        int current = -1;
        for (int i = 0; i < n; i++) {
            if (remaining[i] <= 0 || p[i].arrival > t) continue;
            if (current == -1 || remaining[i] < remaining[current])
                current = i;
        }
        markReady(p, remaining, r, t, current);
        if (current != -1) runOneTick(remaining, r, t, current);
    }
}

static void roundRobin(const vector<Process>& p, int quantum,
                       vector<int>& remaining, ScheduleResult& r, int last) {
    int n = p.size();
    queue<int> readyQueue;
    vector<bool> added(n, false);
    int current = -1, used = 0;
    int expired = -1;

    for (int t = 0; t < last; t++) {
        for (int i = 0; i < n; i++)
            if (!added[i] && p[i].arrival <= t) {
                readyQueue.push(i);
                added[i] = true;
            }
        if (expired != -1) {
            readyQueue.push(expired);
            expired = -1;
        }
        if (current == -1 && !readyQueue.empty()) {
            current = readyQueue.front();
            readyQueue.pop();
            used = 0;
        }
        markReady(p, remaining, r, t, current);
        if (current != -1) {
            used++;
            if (runOneTick(remaining, r, t, current)) current = -1;
            else if (used == quantum) { expired = current; current = -1; }
        }
    }
}

static void feedback(const vector<Process>& p, int algorithm,
                     vector<int>& remaining, ScheduleResult& r, int last) {
    int n = p.size();
    int levels = n + 1;
    vector<queue<int>> queues(levels);
    vector<int> level(n, 0);
    vector<bool> added(n, false);
    int current = -1, used = 0;
    int expired = -1;

    auto anyWaiting = [&]() {
        for (int q = 0; q < levels; q++) if (!queues[q].empty()) return true;
        return false;
    };

    for (int t = 0; t < last; t++) {
        for (int i = 0; i < n; i++)
            if (!added[i] && p[i].arrival <= t) {
                queues[0].push(i);
                added[i] = true;
            }
        if (expired != -1) {
            if (anyWaiting()) level[expired] = min(level[expired] + 1, levels - 1);
            queues[level[expired]].push(expired);
            expired = -1;
        }
        if (current == -1) {
            for (int q = 0; q < levels; q++)
                if (!queues[q].empty()) {
                    current = queues[q].front();
                    queues[q].pop();
                    used = 0;
                    break;
                }
        }
        markReady(p, remaining, r, t, current);
        if (current != -1) {
            used++;
            int quantum = (algorithm == 7) ? (1 << min(level[current], 20)) : 1;
            if (runOneTick(remaining, r, t, current)) current = -1;
            else if (used >= quantum) { expired = current; current = -1; }
        }
    }
}

static void aging(const vector<Process>& p, int quantum,
                  ScheduleResult& r, int last) {
    int n = p.size();
    vector<int> priority(n);
    for (int i = 0; i < n; i++) priority[i] = p[i].priority;

    deque<int> readyList;
    vector<bool> added(n, false);
    int current = -1, used = 0;

    for (int t = 0; t < last; t++) {
        for (int i = 0; i < n; i++)
            if (!added[i] && p[i].arrival <= t) {
                readyList.push_back(i);
                added[i] = true;
            }
        if (current == -1 || used == quantum) {
            int previous = current;
            if (previous != -1) {
                priority[previous] = p[previous].priority;
                readyList.push_back(previous);
            }
            for (int i : readyList)
                if (i != previous) priority[i]++;
            auto best = readyList.begin();
            for (auto it = readyList.begin(); it != readyList.end(); ++it)
                if (priority[*it] > priority[*best]) best = it;
            current = -1;
            if (!readyList.empty()) {
                current = *best;
                readyList.erase(best);
            }
            used = 0;
        }
        for (int i : readyList) r.ready[i][t] = true;
        if (current != -1) {
            r.running[t] = current;
            used++;
        }
    }
}

ScheduleResult simulateAlgorithm(const vector<Process>& processes,
                                 int algorithm, int quantum, int lastInstant) {
    int n = processes.size();
    ScheduleResult result;
    result.running.assign(lastInstant, -1);
    result.ready.assign(n, vector<bool>(lastInstant, false));
    result.finish.assign(n, -1);
    result.firstStart.assign(n, -1);

    vector<int> remaining(n);
    for (int i = 0; i < n; i++) remaining[i] = processes[i].service;

    if (algorithm == 1 || algorithm == 3 || algorithm == 5)
        nonPreemptive(processes, algorithm, remaining, result, lastInstant);
    else if (algorithm == 2) roundRobin(processes, quantum, remaining, result, lastInstant);
    else if (algorithm == 4) srt(processes, remaining, result, lastInstant);
    else if (algorithm == 6 || algorithm == 7)
        feedback(processes, algorithm, remaining, result, lastInstant);
    else if (algorithm == 8) aging(processes, quantum, result, lastInstant);
    return result;
}
