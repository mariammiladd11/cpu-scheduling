#include "scheduling.h"
#include <iomanip>
#include <numeric>

string getAlgorithmName(int algorithm, int quantum) {
    if (algorithm == 1) return "FCFS";
    if (algorithm == 2) return "RR-" + to_string(quantum);
    if (algorithm == 3) return "SPN";
    if (algorithm == 4) return "SRT";
    if (algorithm == 5) return "HRRN";
    if (algorithm == 6) return "FB-1";
    if (algorithm == 7) return "FB-2i";
    if (algorithm == 8) return "Aging";

    return "Unknown";
}

void printTrace(
    const vector<Process>& processes,
    const ScheduleResult& result,
    int lastInstant,
    int algorithm,
    int quantum
) {
    string name = getAlgorithmName(algorithm, quantum);

    cout << left << setw(6) << name;

    for (int t = 0; t <= lastInstant; t++)
        cout << t % 10 << " ";

    cout << endl;

    int lineLength = 6 + 2 * (lastInstant + 1);

    for (int i = 0; i < lineLength; i++)
        cout << "-";

    cout << endl;

    for (int i = 0; i < (int)processes.size(); i++) {
        cout << left << setw(5) << processes[i].name << " ";

        for (int t = 0; t <= lastInstant; t++) {
            char symbol = ' ';

            if (t < (int)result.running.size() &&
                result.running[t] == i) {
                symbol = '*';
            } else if (i < (int)result.ready.size() &&
                       t < (int)result.ready[i].size() &&
                       result.ready[i][t]) {
                symbol = '.';
            }

            cout << "|" << symbol;
        }

        cout << endl;
    }

    for (int i = 0; i < lineLength; i++)
        cout << "-";

    cout << endl << endl;
}

void printStats(
    const vector<Process>& processes,
    const ScheduleResult& result,
    int algorithm,
    int quantum
) {
    int n = processes.size();

    double totalTurnaround = 0;
    double totalNormalized = 0;

    cout << getAlgorithmName(algorithm, quantum) << endl;

    cout << left << setw(11) << "Process" << "|";

    for (const auto& p : processes)
        cout << "  " << p.name << "  |";

    cout << endl;

    cout << left << setw(11) << "Arrival" << "|";

    for (const auto& p : processes)
        cout << "  " << p.arrival << "  |";

    cout << endl;

    cout << left << setw(11) << "Service" << "|";
    cout << right;

    for (const auto& p : processes)
        cout << setw(3) << p.service << " |";

    cout << "Mean|" << endl;

    cout << left << setw(11) << "Finish" << "|";
    cout << right;

    for (int i = 0; i < n; i++)
        cout << setw(3) << result.finish[i] << "  |";

    cout << "-----|" << endl;

    cout << left << setw(11) << "Turnaround" << "|";
    cout << right;

    for (int i = 0; i < n; i++) {
        int turnaround = result.finish[i] - processes[i].arrival;

        totalTurnaround += turnaround;

        cout << setw(3) << turnaround << "  |";
    }

    cout << fixed << setprecision(2)
         << setw(5) << totalTurnaround / n << "|" << endl;

    cout << left << setw(11) << "NormTurn" << "|";
    cout << right;

    for (int i = 0; i < n; i++) {
        double turnaround =
            result.finish[i] - processes[i].arrival;

        double normalized = turnaround / processes[i].service;

        totalNormalized += normalized;

        cout << fixed << setprecision(2) << normalized << "|";
    }

    cout << setw(5) << totalNormalized / n << "|" << endl;

    cout << endl;
}
