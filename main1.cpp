#include <iostream>
#include <sstream>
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
};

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