#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <queue>
using namespace std;

// Struct representing each process (service holds initial priority for Aging)
struct Process {
    char name;
    int arrive;
    int service;
    int left;
    int finish;
};

// 1. First Come First Serve (FCFS)
void fcfs(vector<Process> &p, vector<vector<int>> &m, int n, int last) {
    for (int t = 0; t < last; t++) {
        for (int i = 0; i < n; i++) {
            if (p[i].arrive <= t && p[i].left > 0) {
                m[i][t] = 2;
                p[i].left--;
                if (p[i].left == 0)
                    p[i].finish = t + 1;
                break;
            }
        }
    }
}

// 2. Round Robin (RR) with quantum q
void rr(vector<Process> &p, vector<vector<int>> &m, int n, int last, int q) {
    queue<int> ready;
    int run = -1;
    int time = 0;

    for (int t = 0; t < last; t++) {
        for (int i = 0; i < n; i++) {
            if (p[i].arrive == t)
                ready.push(i);
        }
        if (run != -1 && time == q) {
            ready.push(run);
            run = -1;
        }
        if (run == -1 && !ready.empty()) {
            run = ready.front();
            ready.pop();
            time = 0;
        }
        if (run != -1) {
            m[run][t] = 2;
            p[run].left--;
            time++;
            if (p[run].left == 0) {
                p[run].finish = t + 1;
                run = -1;
            }
        }
    }
}

// 3. Shortest Process Next (SPN) - non-preemptive
void spn(vector<Process> &p, vector<vector<int>> &m, int n, int last) {
    int run = -1;

    for (int t = 0; t < last; t++) {
        if (run == -1) {
            for (int i = 0; i < n; i++) {
                if (p[i].arrive <= t && p[i].left > 0) {
                    if (run == -1 || p[i].service < p[run].service)
                        run = i;
                }
            }
        }
        if (run != -1) {
            m[run][t] = 2;
            p[run].left--;
            if (p[run].left == 0) {
                p[run].finish = t + 1;
                run = -1;
            }
        }
    }
}

// 4. Shortest Remaining Time (SRT) - preemptive
void srt(vector<Process> &p, vector<vector<int>> &m, int n, int last) {
    for (int t = 0; t < last; t++) {
        int run = -1;
        for (int i = 0; i < n; i++) {
            if (p[i].arrive <= t && p[i].left > 0) {
                if (run == -1 || p[i].left < p[run].left)
                    run = i;
            }
        }
        if (run != -1) {
            m[run][t] = 2;
            p[run].left--;
            if (p[run].left == 0)
                p[run].finish = t + 1;
        }
    }
}

// 5. Highest Response Ratio Next (HRRN) - non-preemptive
void hrrn(vector<Process> &p, vector<vector<int>> &m, int n, int last) {
    int run = -1;

    for (int t = 0; t < last; t++) {
        if (run == -1) {
            double best = -1.0;
            for (int i = 0; i < n; i++) {
                if (p[i].arrive <= t && p[i].left > 0) {
                    int wait = t - p[i].arrive;
                    double ratio = (double)(wait + p[i].service) / p[i].service;
                    if (run == -1 || ratio > best) {
                        best = ratio;
                        run = i;
                    }
                }
            }
        }
        if (run != -1) {
            m[run][t] = 2;
            p[run].left--;
            if (p[run].left == 0) {
                p[run].finish = t + 1;
                run = -1;
            }
        }
    }
}

// 6. Feedback with q=1 for all levels (FB-1)
void fb1(vector<Process> &p, vector<vector<int>> &m, int n, int last) {
    vector<queue<int>> ready(last + 1);
    int run = -1;
    int lvl = 0;

    for (int t = 0; t < last; t++) {
        // Push newly arrived processes into level 0
        for (int i = 0; i < n; i++) {
            if (p[i].arrive == t)
                ready[0].push(i);
        }

        // Demote previous process only if another process is waiting
        if (run != -1) {
            bool any = false;
            for (int k = 0; k < (int)ready.size(); k++) {
                if (!ready[k].empty()) {
                    any = true;
                    break;
                }
            }
            if (any)
                ready[lvl + 1].push(run);
            else
                ready[lvl].push(run);
            run = -1;
        }

        // Pick from the highest-priority non-empty queue
        for (int k = 0; k < (int)ready.size(); k++) {
            if (!ready[k].empty()) {
                run = ready[k].front();
                ready[k].pop();
                lvl = k;
                break;
            }
        }

        if (run != -1) {
            m[run][t] = 2;
            p[run].left--;
            if (p[run].left == 0) {
                p[run].finish = t + 1;
                run = -1;
            }
        }
    }
}

// 7. Feedback with q=2^i for level i (FB-2i)
void fb2i(vector<Process> &p, vector<vector<int>> &m, int n, int last) {
    vector<queue<int>> ready(last + 1);
    int run = -1;
    int lvl = 0;
    int time = 0;
    int q = 1;

    for (int t = 0; t < last; t++) {
        for (int i = 0; i < n; i++) {
            if (p[i].arrive == t)
                ready[0].push(i);
        }

        // Reschedule only when the current level's quantum expires
        if (run != -1 && time == q) {
            bool any = false;
            for (int k = 0; k < (int)ready.size(); k++) {
                if (!ready[k].empty()) {
                    any = true;
                    break;
                }
            }
            if (any)
                ready[lvl + 1].push(run);
            else
                ready[lvl].push(run);
            run = -1;
        }

        if (run == -1) {
            for (int k = 0; k < (int)ready.size(); k++) {
                if (!ready[k].empty()) {
                    run = ready[k].front();
                    ready[k].pop();
                    lvl = k;
                    time = 0;
                    q = (lvl < 30) ? (1 << lvl) : last;
                    break;
                }
            }
        }

        if (run != -1) {
            m[run][t] = 2;
            p[run].left--;
            time++;
            if (p[run].left == 0) {
                p[run].finish = t + 1;
                run = -1;
            }
        }
    }
}

// 8. Aging (Xinu-style priority scheduling with quantum q)
void aging(vector<Process> &p, vector<vector<int>> &m, int n, int last, int q) {
    vector<int> ready;
    vector<int> prio(n);
    for (int i = 0; i < n; i++)
        prio[i] = p[i].service;

    int run = -1;
    int time = 0;

    for (int t = 0; t < last; t++) {
        for (int i = 0; i < n; i++) {
            if (p[i].arrive == t)
                ready.push_back(i);
        }

        if (run == -1 || time == q) {
            // Reset running process to its initial priority
            if (run != -1)
                prio[run] = p[run].service;

            // Age all ready processes by 1
            for (int i = 0; i < (int)ready.size(); i++)
                prio[ready[i]]++;

            if (run != -1) {
                ready.push_back(run);
                run = -1;
            }

            // Pick highest priority (earliest in ready list breaks ties)
            if (!ready.empty()) {
                int bestIdx = 0;
                for (int i = 1; i < (int)ready.size(); i++) {
                    if (prio[ready[i]] > prio[ready[bestIdx]])
                        bestIdx = i;
                }
                run = ready[bestIdx];
                ready.erase(ready.begin() + bestIdx);
                time = 0;
            }
        }

        if (run != -1) {
            m[run][t] = 2;
            time++;
        }
    }
}

// Print timeline trace
void trace(vector<Process> &p, vector<vector<int>> &m, int n, int last, string title) {
    cout << title;
    for (int i = title.length(); i < 6; i++)
        cout << " ";
    int num = 0;
    for (int t = 0; t <= last; t++) {
        cout << num << " ";
        num++;
        if (num == 10)
            num = 0;
    }
    cout << endl;

    cout << "------";
    for (int t = 0; t <= last; t++)
        cout << "--";
    cout << endl;

    for (int i = 0; i < n; i++) {
        for (int t = p[i].arrive; t < p[i].finish; t++) {
            if (m[i][t] == 0)
                m[i][t] = 1;
        }
        cout << p[i].name << "     |";
        for (int t = 0; t < last; t++) {
            if (m[i][t] == 2)
                cout << "*|";
            else if (m[i][t] == 1)
                cout << ".|";
            else
                cout << " |";
        }
        cout << " " << endl;
    }

    cout << "------";
    for (int t = 0; t <= last; t++)
        cout << "--";
    cout << endl << endl;
}

// Print statistics table
void stats(vector<Process> &p, int n, string title) {
    double sumTurn = 0;
    double sumNorm = 0;

    cout << title << endl;
    cout << fixed;
    cout.precision(2);

    cout << "Process    |";
    for (int i = 0; i < n; i++)
        cout << "  " << p[i].name << "  |";
    cout << endl;

    cout << "Arrival    |";
    for (int i = 0; i < n; i++) {
        if (p[i].arrive < 10)
            cout << " ";
        cout << " " << p[i].arrive << "  |";
    }
    cout << endl;

    cout << "Service    |";
    for (int i = 0; i < n; i++) {
        if (p[i].service < 10)
            cout << " ";
        cout << " " << p[i].service << "  |";
    }
    cout << " Mean|" << endl;

    cout << "Finish     |";
    for (int i = 0; i < n; i++) {
        if (p[i].finish < 10)
            cout << " ";
        cout << " " << p[i].finish << "  |";
    }
    cout << "-----|" << endl;

    cout << "Turnaround |";
    for (int i = 0; i < n; i++) {
        int turn = p[i].finish - p[i].arrive;
        sumTurn += turn;
        if (turn < 10)
            cout << " ";
        cout << " " << turn << "  |";
    }
    if (sumTurn / n < 10)
        cout << " ";
    cout << sumTurn / n << "|" << endl;

    cout << "NormTurn   |";
    for (int i = 0; i < n; i++) {
        double norm = (double)(p[i].finish - p[i].arrive) / p[i].service;
        sumNorm += norm;
        if (norm < 10)
            cout << " ";
        cout << norm << "|";
    }
    if (sumNorm / n < 10)
        cout << " ";
    cout << sumNorm / n << "|" << endl << endl;
}

int main() {
    string mode, policies, text, part, title;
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
        all.push_back(one);
    }

    stringstream list(policies);
    while (getline(list, part, ',')) {
        p = all;

        vector<vector<int>> m;
        for (int i = 0; i < n; i++) {
            vector<int> row;
            for (int t = 0; t < last; t++)
                row.push_back(0);
            m.push_back(row);
        }
        id = stoi(part);

        switch (id) {
        case 1:
            title = "FCFS";
            fcfs(p, m, n, last);
            break;
        case 2:
            q = stoi(part.substr(2));
            title = "RR-" + to_string(q);
            rr(p, m, n, last, q);
            break;
        case 3:
            title = "SPN";
            spn(p, m, n, last);
            break;
        case 4:
            title = "SRT";
            srt(p, m, n, last);
            break;
        case 5:
            title = "HRRN";
            hrrn(p, m, n, last);
            break;
        case 6:
            title = "FB-1";
            fb1(p, m, n, last);
            break;
        case 7:
            title = "FB-2i";
            fb2i(p, m, n, last);
            break;
        case 8:
            q = stoi(part.substr(2));
            title = "Aging";
            aging(p, m, n, last, q);
            break;
        default:
            continue;
        }

        if (mode[0] == 't')
            trace(p, m, n, last, title);
        else
            stats(p, n, title);
    }


    
    return 0;
    
}