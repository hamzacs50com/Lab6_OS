#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <queue>
using namespace std;

struct Process {
    char name;
    int arrivalTime;
    int burstTime;
    int startTime;
    int finishTime;
    int waitingTime;
    int turnaroundTime;
};


void trace(vector<Process> processes,
           vector<vector<char>> timeline,
           int lastInstant,
           string title) {

    if (title == "FCFS") {
    cout << title << "  ";
}
else if (title == "SPN") {
    cout << title << "   ";
}
else if (title == "SRT") {
    cout << title << "   ";
}

    for (int i = 0; i <= lastInstant; i++) {
        cout << i % 10 << " ";
    }

    cout << endl;

    for (int i = 0; i < 48; i++) {
        cout << "-";
    }

    cout << endl;

    for (int i = 0; i < processes.size(); i++) {

        cout << processes[i].name << "     ";

        for (int t = 0; t < lastInstant; t++) {
            cout << "|" << timeline[i][t];
        }

        cout << "| " << endl;
    }

    for (int i = 0; i < 48; i++) {
        cout << "-";
    }

    cout << endl << endl;
}
void SRT(vector<Process> processes, int lastInstant) {

    vector<int> remainingTime(processes.size());

    for (int i = 0; i < processes.size(); i++) {
        remainingTime[i] = processes[i].burstTime;
    }

    vector<vector<char>> timeline(
        processes.size(),
        vector<char>(lastInstant, ' ')
    );

    int currentTime = 0;
    int completedCount = 0;

    while (completedCount < processes.size()) {

        int selected = -1;

        for (int i = 0; i < processes.size(); i++) {

            if (processes[i].arrivalTime <= currentTime &&
                remainingTime[i] > 0) {

                if (selected == -1 ||
                    remainingTime[i] < remainingTime[selected]) {

                    selected = i;
                }
            }
        }

        if (selected == -1) {
            currentTime++;
            continue;
        }

        timeline[selected][currentTime] = '*';

        remainingTime[selected]--;
        currentTime++;

        if (remainingTime[selected] == 0) {
            completedCount++;
        }
    }

    for (int i = 0; i < processes.size(); i++) {

        for (int t = processes[i].arrivalTime;
             t < currentTime && t < lastInstant; t++) {

            if (timeline[i][t] == ' ') {
                timeline[i][t] = '.';
            }
        }
    }

    trace(processes, timeline, lastInstant, "SRT");
}

void SPN(vector<Process> processes, int lastInstant) {

    vector<int> X(processes.size());

    for (int i = 0; i < processes.size(); i++) {
        X[i] = 0;
    }

    queue<int> readyQueue;
    queue<int> tempQueue;

    int currentTime = 0;
    int completedCount = 0;

    vector<vector<char>> timeline(
        processes.size(),
        vector<char>(lastInstant, ' ')
    );

    while (completedCount < processes.size()) {

        for (int i = 0; i < processes.size(); i++) {

            if (processes[i].arrivalTime <= currentTime && X[i] == 0) {
                readyQueue.push(i);
                X[i] = 1;
            }
        }

        if (readyQueue.empty()) {
            currentTime++;
            continue;
        }

        int selected = readyQueue.front();
        readyQueue.pop();

        while (!readyQueue.empty()) {

            int current = readyQueue.front();
            readyQueue.pop();

            if (processes[current].burstTime <
                processes[selected].burstTime) {

                tempQueue.push(selected);
                selected = current;
            }
            else {
                tempQueue.push(current);
            }
        }

        while (!tempQueue.empty()) {
            readyQueue.push(tempQueue.front());
            tempQueue.pop();
        }

        for (int t = processes[selected].arrivalTime;
             t < currentTime && t < lastInstant; t++) {

            if (timeline[selected][t] == ' ') {
                timeline[selected][t] = '.';
            }
        }

        for (int t = 0; t < processes[selected].burstTime; t++) {

            if (currentTime < lastInstant) {
                timeline[selected][currentTime] = '*';
            }

            currentTime++;
        }

        completedCount++;
    }

    trace(processes, timeline, lastInstant, "SPN");
}

vector<Process> FCFS(vector<Process> processes, int lastInstant) {

    vector<int> order(processes.size());

    for (int i = 0; i < processes.size(); i++) {
        order[i] = i;
    }

    for (int i = 0; i < order.size(); i++) {
        for (int j = i + 1; j < order.size(); j++) {

            if (processes[order[i]].arrivalTime >
                processes[order[j]].arrivalTime) {

                swap(order[i], order[j]);
            }
        }
    }

    vector<vector<char>> timeline(
        processes.size(),
        vector<char>(lastInstant, ' ')
    );

    int currentTime = 0;

    for (int i = 0; i < order.size(); i++) {

        int j = order[i];

        if (currentTime < processes[j].arrivalTime) {
            currentTime = processes[j].arrivalTime;
        }

        processes[j].startTime = currentTime;

        processes[j].finishTime =
            processes[j].startTime + processes[j].burstTime;

        processes[j].waitingTime =
            processes[j].startTime - processes[j].arrivalTime;

        processes[j].turnaroundTime =
            processes[j].finishTime - processes[j].arrivalTime;

        for (int t = processes[j].arrivalTime;
             t < processes[j].startTime && t < lastInstant; t++) {

            timeline[j][t] = '.';
        }

        for (int t = processes[j].startTime;
             t < processes[j].finishTime && t < lastInstant; t++) {

            timeline[j][t] = '*';
        }

        currentTime = processes[j].finishTime;
    }

    trace(processes, timeline, lastInstant, "FCFS");

    return processes;
}

int main() {

    string mode;
    string policyLine;
    string policy = "";

    int lastInstant;
    int numberOfProcesses;

    string name, arrival, value;

    vector<int> policies;
    vector<Process> processes;

    getline(cin, mode);
    getline(cin, policyLine);

    for (int i = 0; i <= policyLine.length(); i++) {

        if (i == policyLine.length() || policyLine[i] == ',') {

            policies.push_back(stoi(policy));
            policy = "";

        }
        else {
            policy += policyLine[i];
        }
    }

    cin >> lastInstant;
    cin >> numberOfProcesses;
    cin.ignore();

    for (int i = 0; i < numberOfProcesses; i++) {

        getline(cin, name, ',');
        getline(cin, arrival, ',');
        getline(cin, value);

        Process p;

        p.name = name[0];
        p.arrivalTime = stoi(arrival);
        p.burstTime = stoi(value);

        processes.push_back(p);
    }

    for (int i = 0; i < policies.size(); i++) {

        switch (policies[i]) {

            case 1:
                FCFS(processes, lastInstant);
                break;
            case 4:
                    SRT(processes, lastInstant);
                     break;

            case 3:
                SPN(processes, lastInstant);
                break;
        }
    }

    return 0;
}