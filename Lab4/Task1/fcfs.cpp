#include <iostream>
#include <queue>
using namespace std;

struct process {
    int pid;
    int arrivalTime;
    int burstTime;
    int waitTime;
    int turnaroundTime;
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

        readyQueue.push(p);
    }

    // Move processes out of the queue into an array so we can compute
    // waiting time based on the previous process (FCFS = arrival order)
    process processes[n];
    int index = 0;
    while (!readyQueue.empty()) {
        processes[index] = readyQueue.front();
        readyQueue.pop();
        index++;
    }

    // First process never waits
    processes[0].waitTime = 0;

    // wt[i] = bt[i-1] + wt[i-1]
    for (int i = 1; i < n; i++) {
        processes[i].waitTime = processes[i - 1].burstTime + processes[i - 1].waitTime;
    }

    // turnaround time = waiting time + burst time
    int totalWait = 0, totalTurnaround = 0;
    for (int i = 0; i < n; i++) {
        processes[i].turnaroundTime = processes[i].waitTime + processes[i].burstTime;
        totalWait += processes[i].waitTime;
        totalTurnaround += processes[i].turnaroundTime;
    }

    // Display results
    cout << "\nPID\tBurst\tWait\tTurnaround" << endl;
    for (int i = 0; i < n; i++) {
        cout << processes[i].pid << "\t"
             << processes[i].burstTime << "\t"
             << processes[i].waitTime << "\t"
             << processes[i].turnaroundTime << endl;
    }

    cout << "\nAverage Waiting Time: " << (double)totalWait / n << endl;
    cout << "Average Turnaround Time: " << (double)totalTurnaround / n << endl;

    return 0;
}
