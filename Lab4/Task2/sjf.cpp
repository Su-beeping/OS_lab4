#include <iostream>
#include <queue>
using namespace std;

struct process {
    int pid;
    int arrivalTime;
    int burstTime;
    int waitTime;
    int turnaroundTime;
    bool done;
};

int main() {
    int n;

    cout << "Enter number of processes: ";
    cin >> n;

    queue<process> readyQueue;

    // Input processes and push into the ready queue
    for (int i = 0; i < n; i++) {
        process p;
        p.pid = i + 1;

        cout << "\nProcess " << p.pid << endl;
        cout << "Enter arrival time: ";
        cin >> p.arrivalTime;
        cout << "Enter burst time: ";
        cin >> p.burstTime;

        p.waitTime = 0;
        p.turnaroundTime = 0;
        p.done = false;

        readyQueue.push(p);
    }

    // Move everything into an array (we need random access to pick
    // the shortest job among arrived processes, which a plain queue can't do)
    process processes[n];
    int index = 0;
    while (!readyQueue.empty()) {
        processes[index] = readyQueue.front();
        readyQueue.pop();
        index++;
    }

    int completed = 0;
    int currentTime = 0;
    int totalWait = 0, totalTurnaround = 0;

    // Order in which processes actually get executed (for display)
    int order[n];
    int orderIndex = 0;

    while (completed < n) {
        // Among processes that have arrived (arrivalTime <= currentTime)
        // and are not yet done, pick the one with the smallest burst time
        int shortest = -1;

        for (int i = 0; i < n; i++) {
            if (!processes[i].done && processes[i].arrivalTime <= currentTime) {
                if (shortest == -1 || processes[i].burstTime < processes[shortest].burstTime) {
                    shortest = i;
                }
            }
        }

        // If nobody has arrived yet, jump time forward to the next arrival
        if (shortest == -1) {
            int nextArrival = -1;
            for (int i = 0; i < n; i++) {
                if (!processes[i].done) {
                    if (nextArrival == -1 || processes[i].arrivalTime < nextArrival) {
                        nextArrival = processes[i].arrivalTime;
                    }
                }
            }
            currentTime = nextArrival;
            continue;
        }

        // Run the selected process to completion (non-preemptive)
        processes[shortest].waitTime = currentTime - processes[shortest].arrivalTime;
        currentTime += processes[shortest].burstTime;
        processes[shortest].turnaroundTime = processes[shortest].waitTime + processes[shortest].burstTime;
        processes[shortest].done = true;

        totalWait += processes[shortest].waitTime;
        totalTurnaround += processes[shortest].turnaroundTime;

        order[orderIndex++] = shortest;
        completed++;
    }

    // Display results in execution order
    cout << "\nPID\tBurst\tWait\tTurnaround" << endl;
    for (int i = 0; i < n; i++) {
        int idx = order[i];
        cout << processes[idx].pid << "\t"
             << processes[idx].burstTime << "\t"
             << processes[idx].waitTime << "\t"
             << processes[idx].turnaroundTime << endl;
    }

    cout << "\nAverage Waiting Time: " << (double)totalWait / n << endl;
    cout << "Average Turnaround Time: " << (double)totalTurnaround / n << endl;

    return 0;
}
