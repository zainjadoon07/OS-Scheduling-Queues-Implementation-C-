//#include <iostream>
//#include <vector>
//#include <queue>
//#include <iomanip>
//using namespace std;
//
//class Process {
//public:
//    string pid, type;
//    int arrival, burst, remaining;
//    int currentQueue;
//    int completion, turnaround, waiting;
//    int waitStartTime;
//    bool arrived;
//
//    Process(string p = "", string t = "", int a = 0, int b = 0)
//        : pid(p), type(t), arrival(a), burst(b), remaining(b),
//        currentQueue(1), completion(0), turnaround(0), waiting(0),
//        waitStartTime(-1), arrived(false) {}
//};
//
//const int TQ = 5;
//const int PROMOTION_TIME = 10;
//
//vector<Process> processes;
//queue<int> Q1, Q2, Q3;
//vector<pair<string, pair<int, int>>> gantt;
//int n;
//
//void addToGantt(string pid, int start, int end) {
//    if (!gantt.empty() && gantt.back().first == pid && gantt.back().second.second == start) {
//        gantt.back().second.second = end;
//    }
//    else {
//        gantt.push_back({ pid, {start, end} });
//    }
//}
//
//void checkArrivals(int time) {
//    for (int i = 0; i < n; i++) {
//        if (processes[i].arrival == time && !processes[i].arrived) {
//            processes[i].arrived = true;
//            processes[i].currentQueue = 1;
//            processes[i].waitStartTime = time;
//            Q1.push(i);
//        }
//    }
//}
//
//void checkPromotions(int time) {
//    queue<int> tempQ3;
//    while (!Q3.empty()) {
//        int idx = Q3.front();
//        Q3.pop();
//        if (time - processes[idx].waitStartTime >= PROMOTION_TIME) {
//            processes[idx].currentQueue = 2;
//            processes[idx].waitStartTime = time;
//            Q2.push(idx);
//        }
//        else {
//            tempQ3.push(idx);
//        }
//    }
//    Q3 = tempQ3;
//
//    queue<int> tempQ2;
//    while (!Q2.empty()) {
//        int idx = Q2.front();
//        Q2.pop();
//        if (time - processes[idx].waitStartTime >= PROMOTION_TIME) {
//            processes[idx].currentQueue = 1;
//            processes[idx].waitStartTime = time;
//            Q1.push(idx);
//        }
//        else {
//            tempQ2.push(idx);
//        }
//    }
//    Q2 = tempQ2;
//}
//
//void executeQ1_RR(int& time) {
//    int idx = Q1.front();
//    Q1.pop();
//
//    int execTime = min(TQ, processes[idx].remaining);
//    int startTime = time;
//
//    for (int t = 0; t < execTime; t++) {
//        processes[idx].remaining--;
//        time++;
//        checkArrivals(time);
//    }
//
//    addToGantt(processes[idx].pid, startTime, time);
//
//    if (processes[idx].remaining == 0) {
//        processes[idx].completion = time;
//        cout << "Time " << time << ": " << processes[idx].pid << " COMPLETED in Q1\n";
//    }
//    else if (execTime == TQ) {
//        processes[idx].currentQueue = 2;
//        processes[idx].waitStartTime = time;
//        Q2.push(idx);
//        cout << "Time " << time << ": " << processes[idx].pid << " demoted to Q2 (remaining=" << processes[idx].remaining << ")\n";
//    }
//    else {
//        processes[idx].waitStartTime = time;
//        Q1.push(idx);
//        cout << "Time " << time << ": " << processes[idx].pid << " stays in Q1 (remaining=" << processes[idx].remaining << ")\n";
//    }
//}
//
//void executeQ2_SRTF(int& time) {
//    if (Q2.empty()) return;
//
//    // Get all processes from Q2 and find shortest
//    vector<int> q2Procs;
//    while (!Q2.empty()) {
//        q2Procs.push_back(Q2.front());
//        Q2.pop();
//    }
//
//    // DEBUG: Print Q2 contents when there are multiple processes
//    if (q2Procs.size() > 1 || time >= 44) {
//        cout << "Time " << time << " Q2 has: ";
//        for (int idx : q2Procs) {
//            cout << processes[idx].pid << "(" << processes[idx].remaining << ") ";
//        }
//    }
//
//    // Find shortest remaining time
//    int shortest = q2Procs[0];
//    for (int idx : q2Procs) {
//        if (processes[idx].remaining < processes[shortest].remaining) {
//            shortest = idx;
//        }
//    }
//
//    if (q2Procs.size() > 1 || time >= 44) {
//        cout << " -> Executing: " << processes[shortest].pid << endl;
//    }
//
//    // Put others back
//    for (int idx : q2Procs) {
//        if (idx != shortest) {
//            Q2.push(idx);
//        }
//    }
//
//    // Execute for 1 time unit
//    addToGantt(processes[shortest].pid, time, time + 1);
//    processes[shortest].remaining--;
//    time++;
//    checkArrivals(time);
//
//    if (processes[shortest].remaining == 0) {
//        processes[shortest].completion = time;
//    }
//    else if (!Q1.empty()) {
//        processes[shortest].currentQueue = 3;
//        processes[shortest].waitStartTime = time;
//        Q3.push(shortest);
//    }
//    else {
//        processes[shortest].waitStartTime = time;
//        Q2.push(shortest);
//    }
//}
//
//void executeQ3_FCFS(int& time) {
//    int idx = Q3.front();
//    Q3.pop();
//
//    int startTime = time;
//    while (processes[idx].remaining > 0) {
//        processes[idx].remaining--;
//        time++;
//        checkArrivals(time);
//
//        // Check if higher priority queue has process
//        if (!Q1.empty() || !Q2.empty()) {
//            addToGantt(processes[idx].pid, startTime, time);
//            processes[idx].waitStartTime = time;
//            Q3.push(idx);
//            return;
//        }
//    }
//
//    addToGantt(processes[idx].pid, startTime, time);
//    processes[idx].completion = time;
//}
//
//bool allDone() {
//    for (int i = 0; i < n; i++) {
//        if (processes[i].remaining > 0) return false;
//    }
//    return true;
//}
//
//void printResults() {
//    cout << "\n=== GANTT CHART ===\n" << string(70, '-') << endl;
//    int count = 0;
//    for (auto& g : gantt) {
//        cout << g.first << "(" << g.second.first << "-" << g.second.second << ") | ";
//        if (++count % 5 == 0) cout << endl;
//    }
//    cout << "\n" << string(70, '-') << endl;
//
//    cout << "\n=== RESULTS ===\n";
//    cout << left << setw(6) << "PID" << setw(12) << "Type" << setw(9) << "Arrival"
//        << setw(8) << "Burst" << setw(11) << "Completion" << setw(11) << "Turnaround"
//        << setw(8) << "Waiting" << endl;
//    cout << string(70, '-') << endl;
//
//    double totalTAT = 0, totalWT = 0;
//    for (int i = 0; i < n; i++) {
//        processes[i].turnaround = processes[i].completion - processes[i].arrival;
//        processes[i].waiting = processes[i].turnaround - processes[i].burst;
//        totalTAT += processes[i].turnaround;
//        totalWT += processes[i].waiting;
//
//        cout << left << setw(6) << processes[i].pid << setw(12) << processes[i].type
//            << setw(9) << processes[i].arrival << setw(8) << processes[i].burst
//            << setw(11) << processes[i].completion << setw(11) << processes[i].turnaround
//            << setw(8) << processes[i].waiting << endl;
//    }
//
//    cout << string(70, '-') << endl;
//    cout << fixed << setprecision(2);
//    cout << "Average Turnaround Time: " << totalTAT / n << endl;
//    cout << "Average Waiting Time   : " << totalWT / n << endl;
//}
//
//int main() {
//    processes = {
//        {"P1", "System", 0, 7},
//        {"P2", "Interactive", 1, 3},
//        {"P3", "Background", 2, 18},
//        {"P4", "System", 2, 5},
//        {"P5", "Interactive", 4, 9},
//        {"P6", "Background", 5, 11},
//        {"P7", "System", 6, 4},
//        {"P8", "Interactive", 7, 6},
//        {"P9", "Background", 8, 14},
//        {"P10", "Interactive", 9, 2}
//    };
//    n = processes.size();
//
//    cout << "=== MLFQ SCHEDULING ===\n";
//    cout << "Q1: RR (TQ=" << TQ << ") | Q2: SRTF | Q3: FCFS\n";
//    cout << "Promotion after " << PROMOTION_TIME << " time units\n\n";
//
//    int time = 0;
//    while (!allDone()) {
//        checkArrivals(time);
//        checkPromotions(time);
//
//        if (!Q1.empty()) {
//            executeQ1_RR(time);
//        }
//        else if (!Q2.empty()) {
//            executeQ2_SRTF(time);
//        }
//        else if (!Q3.empty()) {
//            executeQ3_FCFS(time);
//        }
//        else {
//            time++;
//        }
//
//        if (time > 1000) {
//            cout << "ERROR: time limit exceeded\n";
//            break;
//        }
//    }
//
//    printResults();
//    return 0;
//}