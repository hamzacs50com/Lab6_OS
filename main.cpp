#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <queue>
using namespace std;

struct Process {
    char name;
    int arrive;
    int service;
    int left;
    int finish;
    string line;
};

// First Come First Serve
void fcfs(vector<Process> &p, int n, int last) {
    for (int t = 0; t < last; t++) {
        for (int i = 0; i < n; i++) {
            if (p[i].arrive <= t && p[i].left > 0) {
                p[i].line[t] = '*';
                p[i].left--;

                if (p[i].left == 0)
                    p[i].finish = t + 1;

                break;
            }
        }
    }
}

// Round Robin
void rr(vector<Process> &p, int n, int last, int q) {
    queue<int> ready;
    int current = -1;
    int slice = 0;

    for (int t = 0; t < last; t++) {
        for (int i = 0; i < n; i++) {
            if (p[i].arrive == t)
                ready.push(i);
        }

        if (current != -1 && slice == q) {
            ready.push(current);
            current = -1;
        }

        if (current == -1 && !ready.empty()) {
            current = ready.front();
            ready.pop();
            slice = 0;
        }

        if (current != -1) {
            p[current].line[t] = '*';
            p[current].left--;
            slice++;

            if (p[current].left == 0) {
                p[current].finish = t + 1;
                current = -1;
            }
        }
    }
}

// Shortest Process Next
void spn(vector<Process> &p, int n, int last) {
    int current = -1;

    for (int t = 0; t < last; t++) {
        if (current == -1) {
            for (int i = 0; i < n; i++) {
                if (p[i].arrive <= t && p[i].left > 0) {
                    if (current == -1 || p[i].service < p[current].service)
                        current = i;
                }
            }
        }

        if (current != -1) {
            p[current].line[t] = '*';
            p[current].left--;

            if (p[current].left == 0) {
                p[current].finish = t + 1;
                current = -1;
            }
        }
    }
}

// Shortest Remaining Time
void srt(vector<Process> &p, int n, int last) {
    for (int t = 0; t < last; t++) {
        int current = -1;

        for (int i = 0; i < n; i++) {
            if (p[i].arrive <= t && p[i].left > 0) {
                if (current == -1 || p[i].left < p[current].left)
                    current = i;
            }
        }

        if (current != -1) {
            p[current].line[t] = '*';
            p[current].left--;

            if (p[current].left == 0)
                p[current].finish = t + 1;
        }
    }
}

// Trace
void trace(vector<Process> &p, int n, int last, string title) {
    cout << title;

    for (int i = title.length(); i < 6; i++)
        cout << " ";

    for (int t = 0; t <= last; t++)
        cout << t % 10 << " ";

    cout << endl;

    for (int i = 0; i < last * 2 + 8; i++)
        cout << "-";

    cout << endl;

    for (int i = 0; i < n; i++) {
        cout << p[i].name << "     |";

        for (int t = 0; t < last; t++) {
            if (t < p[i].arrive || t >= p[i].finish)
                cout << " |";
            else if (p[i].line[t] == '*')
                cout << "*|";
            else
                cout << ".|";
        }

        cout << " " << endl;
    }

    for (int i = 0; i < last * 2 + 8; i++)
        cout << "-";

    cout << endl << endl;
}

// Statistics
void stats(vector<Process> &p, int n, string title) {
    double sumTurn = 0;
    double sumNorm = 0;

    cout << title << endl;
    cout << fixed << setprecision(2);

    cout << "Process    |";
    for (int i = 0; i < n; i++)
        cout << "  " << p[i].name << "  |";
    cout << endl;

    cout << "Arrival    |";
    for (int i = 0; i < n; i++)
        cout << "  " << p[i].arrive << "  |";
    cout << endl;

    cout << "Service    |";
    for (int i = 0; i < n; i++)
        cout << "  " << p[i].service << "  |";
    cout << " Mean|" << endl;

    cout << "Finish     |";
    for (int i = 0; i < n; i++) {
        if (p[i].finish < 10)
            cout << "  " << p[i].finish << "  |";
        else
            cout << " " << p[i].finish << "  |";
    }
    cout << "-----|" << endl;

    cout << "Turnaround |";
    for (int i = 0; i < n; i++) {
        int turn = p[i].finish - p[i].arrive;
        sumTurn += turn;

        if (turn < 10)
            cout << "  " << turn << "  |";
        else
            cout << " " << turn << "  |";
    }

    if (sumTurn / n < 10)
        cout << " ";
    cout << sumTurn / n << "|" << endl;

    cout << "NormTurn   |";
    for (int i = 0; i < n; i++) {
        double norm = (double)(p[i].finish - p[i].arrive) / p[i].service;
        sumNorm += norm;

        cout << " " << norm << "|";
    }

    if (sumNorm / n < 10)
        cout << " ";
    cout << sumNorm / n << "|" << endl << endl;
}

int main() {
    string mode, policies, text, policy, title;
    int last, n, id, q;

    vector<Process> all;
    vector<Process> p;
    Process one;

    getline(cin, mode);
    getline(cin, policies);
    getline(cin, text);
    last = stoi(text);

    getline(cin, text);
    n = stoi(text);

    for (int i = 0; i < n; i++) {
        getline(cin, text, ',');
        one.name = text[0];

        getline(cin, text, ',');
        one.arrive = stoi(text);

        getline(cin, text);
        one.service = stoi(text);

        one.left = one.service;
        one.finish = last;
        one.line = "";

        for (int t = 0; t < last; t++)
            one.line += ' ';

        all.push_back(one);
    }

    policy = "";

    for (int i = 0; i <= policies.length(); i++) {
        if (i == policies.length() || policies[i] == ',') {
            if (policy != "") {
                p = all;
                id = stoi(policy);

                switch (id) {
                case 1:
                    title = "FCFS";
                    fcfs(p, n, last);
                    break;

                case 2:
                    q = stoi(policy.substr(2));
                    title = "RR-" + to_string(q);
                    rr(p, n, last, q);
                    break;

                case 3:
                    title = "SPN";
                    spn(p, n, last);
                    break;

                case 4:
                    title = "SRT";
                    srt(p, n, last);
                    break;

                default:
                    policy = "";
                    continue;
                }

                if (mode[0] == 't')
                    trace(p, n, last, title);
                else
                    stats(p, n, title);
            }

            policy = "";
        }
        else {
            policy += policies[i];
        }
    }

    return 0;
}