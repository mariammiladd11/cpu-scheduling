#include "scheduling.h"
#include <algorithm>
#include <queue>
#include <deque>
#include <climits>

ScheduleResult simulateAlgorithm(
    const vector<Process>& processes,
    int algorithm,
    int quantum,
    int lastInstant
) {
    int n = processes.size();

    ScheduleResult result;
    result.running.assign(lastInstant, -1);
    result.ready.assign(n, vector<bool>(lastInstant, false));
    result.finish.assign(n, -1);
    result.firstStart.assign(n, -1);

    vector<int> remaining(n);

    for (int i = 0; i < n; i++)
        remaining[i] = processes[i].service;

    if (algorithm == 1 || algorithm == 3) {
        int current = -1;

        for (int t = 0; t < lastInstant; t++) {
            if (current == -1) {
                int best = -1;

                for (int i = 0; i < n; i++) {
                    if (remaining[i] > 0 && processes[i].arrival <= t) {
                        if (best == -1 ||
                            (algorithm == 1 &&
                             processes[i].arrival < processes[best].arrival) ||
                            (algorithm == 3 &&
                             processes[i].service < processes[best].service) ||
                            (processes[i].arrival == processes[best].arrival &&
                             i < best)) {
                            best = i;
                        }
                    }
                }

                current = best;
            }

            for (int i = 0; i < n; i++) {
                if (i != current && remaining[i] > 0 &&
                    processes[i].arrival <= t)
                    result.ready[i][t] = true;
            }

            if (current != -1) {
                result.running[t] = current;

                if (result.firstStart[current] == -1)
                    result.firstStart[current] = t;

                remaining[current]--;

                if (remaining[current] == 0) {
                    result.finish[current] = t + 1;
                    current = -1;
                }
            }
        }
    }

    else if (algorithm == 2) {
        queue<int> readyQueue;
        vector<bool> added(n, false);

        int current = -1;
        int used = 0;

        for (int t = 0; t < lastInstant; t++) {
            for (int i = 0; i < n; i++) {
                if (!added[i] && processes[i].arrival <= t) {
                    readyQueue.push(i);
                    added[i] = true;
                }
            }

            if (current == -1 && !readyQueue.empty()) {
                current = readyQueue.front();
                readyQueue.pop();
                used = 0;
            }

            for (int i = 0; i < n; i++) {
                if (i != current && remaining[i] > 0 &&
                    processes[i].arrival <= t)
                    result.ready[i][t] = true;
            }

            if (current != -1) {
                result.running[t] = current;

                if (result.firstStart[current] == -1)
                    result.firstStart[current] = t;

                remaining[current]--;
                used++;

                if (remaining[current] == 0) {
                    result.finish[current] = t + 1;
                    current = -1;
                } else if (used == quantum) {
                    readyQueue.push(current);
                    current = -1;
                }
            }
        }
    }

    else if (algorithm == 4) {
        for (int t = 0; t < lastInstant; t++) {
            int current = -1;

            for (int i = 0; i < n; i++) {
                if (remaining[i] > 0 && processes[i].arrival <= t) {
                    if (current == -1 ||
                        remaining[i] < remaining[current] ||
                        (remaining[i] == remaining[current] &&
                         processes[i].arrival < processes[current].arrival))
                        current = i;
                }
            }

            for (int i = 0; i < n; i++) {
                if (i != current && remaining[i] > 0 &&
                    processes[i].arrival <= t)
                    result.ready[i][t] = true;
            }

            if (current != -1) {
                result.running[t] = current;

                if (result.firstStart[current] == -1)
                    result.firstStart[current] = t;

                remaining[current]--;

                if (remaining[current] == 0)
                    result.finish[current] = t + 1;
            }
        }
    }

    else if (algorithm == 5) {
        int current = -1;

        for (int t = 0; t < lastInstant; t++) {
            if (current == -1) {
                double bestRatio = -1;

                for (int i = 0; i < n; i++) {
                    if (remaining[i] > 0 && processes[i].arrival <= t) {
                        int waiting = t - processes[i].arrival;
                        double ratio =
                            (double)(waiting + processes[i].service) /
                            processes[i].service;

                        if (ratio > bestRatio) {
                            bestRatio = ratio;
                            current = i;
                        }
                    }
                }
            }

            for (int i = 0; i < n; i++) {
                if (i != current && remaining[i] > 0 &&
                    processes[i].arrival <= t)
                    result.ready[i][t] = true;
            }

            if (current != -1) {
                result.running[t] = current;

                if (result.firstStart[current] == -1)
                    result.firstStart[current] = t;

                remaining[current]--;

                if (remaining[current] == 0) {
                    result.finish[current] = t + 1;
                    current = -1;
                }
            }
        }
    }

    else if (algorithm == 6 || algorithm == 7) {
        vector<queue<int>> queues(n + 1);
        vector<int> level(n, 0);
        vector<int> used(n, 0);
        vector<bool> added(n, false);

        int current = -1;
        int currentLevel = 0;

        for (int t = 0; t < lastInstant; t++) {
            for (int i = 0; i < n; i++) {
                if (!added[i] && processes[i].arrival <= t) {
                    queues[0].push(i);
                    added[i] = true;
                }
            }

            int highest = -1;

            for (int q = 0; q <= n; q++) {
                if (!queues[q].empty()) {
                    highest = q;
                    break;
                }
            }

            if (current != -1 && highest != -1 &&
                highest < currentLevel) {
                queues[currentLevel].push(current);
                current = -1;
            }

            if (current == -1) {
                for (int q = 0; q <= n; q++) {
                    if (!queues[q].empty()) {
                        current = queues[q].front();
                        queues[q].pop();
                        currentLevel = q;
                        break;
                    }
                }
            }

            for (int i = 0; i < n; i++) {
                if (i != current && remaining[i] > 0 &&
                    processes[i].arrival <= t)
                    result.ready[i][t] = true;
            }

            if (current != -1) {
                result.running[t] = current;

                if (result.firstStart[current] == -1)
                    result.firstStart[current] = t;

                remaining[current]--;
                used[current]++;

                int slice = 1;

                if (algorithm == 7)
                    slice = 1 << currentLevel;

                if (remaining[current] == 0) {
                    result.finish[current] = t + 1;
                    current = -1;
                } else if (used[current] >= slice) {
                    level[current] = min(currentLevel + 1, n);
                    queues[level[current]].push(current);
                    used[current] = 0;
                    current = -1;
                }
            }
        }
    }

    else if (algorithm == 8) {
        vector<int> dynamicPriority(n);

        for (int i = 0; i < n; i++)
            dynamicPriority[i] = processes[i].priority;

        deque<int> readyQueue;

        int current = -1;
        int used = 0;

        for (int t = 0; t < lastInstant; t++) {
            for (int i = 0; i < n; i++) {
                if (processes[i].arrival == t)
                    readyQueue.push_back(i);
            }

            if (current == -1 || used == quantum) {
                int previous = current;

                if (previous != -1) {
                    dynamicPriority[previous] =
                        processes[previous].priority;

                    readyQueue.push_back(previous);
                }

                current = -1;

                for (int i : readyQueue) {
                    if (i != previous)
                        dynamicPriority[i]++;
                }

                if (!readyQueue.empty()) {
                    auto best = readyQueue.begin();

                    for (auto it = readyQueue.begin();
                         it != readyQueue.end(); ++it) {
                        if (dynamicPriority[*it] >
                            dynamicPriority[*best]) {
                            best = it;
                        }
                    }

                    current = *best;
                    readyQueue.erase(best);
                }

                used = 0;
            }

            for (int i : readyQueue)
                result.ready[i][t] = true;

            if (current != -1) {
                result.running[t] = current;
                used++;
            }
        }
    }

    return result;
}
