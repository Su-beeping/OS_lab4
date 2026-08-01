#include <iostream>
using namespace std;

struct process {
    int pid;
    int arrivalTime;
    int burstTime;
    int remainingTime;
    int waitTime;
    int turnaroundTime;
    bool done;
};

int main() {
    int n;

    cout << "Enter number of processes: ";
    cin >> n;

    process processes[n];

    // Input processes
    for (int i = 0; i < n; i++) {
        processes[i].pid = i + 1;

        cout << "\nProcess " << processes[i].pid << endl;
        cout << "Enter arrival time: ";
        cin >> processes[i].arrivalTime;
        cout << "Enter burst time: ";
        cin >> processes[i].burstTime;

        processes[i].remainingTime = processes[i].burstTime;
        processes[i].waitTime = 0;
        processes[i].turnaroundTime = 0;
        processes[i].done = false;
    }

    int completed = 0;
    int currentTime = 0;

    // Simulate time unit by unit, always running whichever arrived
    // process has the smallest REMAINING time (this allows preemption)
    while (completed < n) {
        int shortest = -1;

        for (int i = 0; i < n; i++) {
            if (!processes[i].done && processes[i].arrivalTime <= currentTime) {
                if (shortest == -1 || processes[i].remainingTime < processes[shortest].remainingTime) {
                    shortest = i;
                }
            }
        }

        // No process has arrived yet at this time tick, just advance time
        if (shortest == -1) {
            currentTime++;
            continue;
        }

        // Run the chosen process for exactly 1 time unit
        processes[shortest].remainingTime--;
        currentTime++;

        // If it just finished, record its stats
        if (processes[shortest].remainingTime == 0) {
            processes[shortest].done = true;
            processes[shortest].turnaroundTime = currentTime - processes[shortest].arrivalTime;
            processes[shortest].waitTime = processes[shortest].turnaroundTime - processes[shortest].burstTime;
            completed++;
        }
    }

    // Display results
    int totalWait = 0, totalTurnaround = 0;
    cout << "\nPID\tBurst\tWait\tTurnaround" << endl;
    for (int i = 0; i < n; i++) {
        cout << processes[i].pid << "\t"
             << processes[i].burstTime << "\t"
             << processes[i].waitTime << "\t"
             << processes[i].turnaroundTime << endl;
        totalWait += processes[i].waitTime;
        totalTurnaround += processes[i].turnaroundTime;
    }

    cout << "\nAverage Waiting Time: " << (double)totalWait / n << endl;
    cout << "Average Turnaround Time: " << (double)totalTurnaround / n << endl;

    return 0;
}
