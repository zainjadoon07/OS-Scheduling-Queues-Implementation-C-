//#include <iostream>
//#include <vector>
//#include <queue>
//#include <iomanip>
//#include <climits>
//using namespace std;
//
//class Process {
//public:
//    string pid;
//    string type;
//    int arrival;
//    int burst;
//    int remaining;
//    int queueNo;
//    int completion;
//    int turnaround;
//    int waiting;
//    bool arrived;
//
//    Process(string p = "", string t = "", int a = 0, int b = 0, int q = 0)
//        : pid(p), type(t), arrival(a), burst(b), remaining(b),
//        queueNo(q), completion(0), turnaround(0), waiting(0), arrived(false) {}
//};
//
//const int TIME_QUANTUM = 9;
//
//class MLQScheduler {
//private:
//    vector<Process> processes;
//    queue<int> Q1, Q2, Q3;  // Store indices
//    int n;
//    vector<pair<string, pair<int, int>>> gantt;  // {pid, {start, end}}
//
//    void printProcessTable() {
//        cout << left << setw(8) << "PID"
//            << setw(15) << "Type"
//            << setw(12) << "Arrival"
//            << setw(10) << "Burst"
//            << setw(8) << "Queue" << endl;
//        cout << string(65, '-') << endl;
//
//        for (int i = 0; i < n; i++) {
//            cout << left << setw(8) << processes[i].pid
//                << setw(15) << processes[i].type
//                << setw(12) << processes[i].arrival
//                << setw(10) << processes[i].burst
//                << "Q" << processes[i].queueNo << endl;
//        }
//        cout << string(65, '-') << endl << endl;
//    }
//
//    void checkArrivals(int time) {
//        for (int i = 0; i < n; i++) {
//            if (processes[i].arrival == time && !processes[i].arrived) {
//                processes[i].arrived = true;
//
//                // Add to respective queue
//                if (processes[i].queueNo == 1) {
//                    Q1.push(i);
//                }
//                else if (processes[i].queueNo == 2) {
//                    Q2.push(i);
//                }
//                else {
//                    Q3.push(i);
//                }
//            }
//        }
//    }
//
//    void addToGantt(string pid, int start, int end) {
//        if (!gantt.empty() && gantt.back().first == pid && gantt.back().second.second == start) {
//            gantt.back().second.second = end;
//        }
//        else {
//            gantt.push_back({ pid, {start, end} });
//        }
//    }
//
//    int executeSRTF(int time) {
//        if (Q1.empty()) return -1;
//
//        // Find process with shortest remaining time in Q1
//        vector<int> q1_processes;
//        while (!Q1.empty()) {
//            q1_processes.push_back(Q1.front());
//            Q1.pop();
//        }
//
//        int shortest_idx = q1_processes[0];
//        for (int idx : q1_processes) {
//            if (processes[idx].remaining < processes[shortest_idx].remaining) {
//                shortest_idx = idx;
//            }
//        }
//
//        // Put back all except the one we're executing
//        for (int idx : q1_processes) {
//            if (idx != shortest_idx) {
//                Q1.push(idx);
//            }
//        }
//
//        // Execute for 1 time unit
//        processes[shortest_idx].remaining--;
//        addToGantt(processes[shortest_idx].pid, time, time + 1);
//
//        // If not done, put back in Q1
//        if (processes[shortest_idx].remaining > 0) {
//            Q1.push(shortest_idx);
//        }
//        else {
//            processes[shortest_idx].completion = time + 1;
//        }
//
//        return shortest_idx;
//    }
//
//    int executeRoundRobin(int time) {
//        if (Q2.empty()) return -1;
//
//        int idx = Q2.front();
//        Q2.pop();
//
//        int exec_time = min(TIME_QUANTUM, processes[idx].remaining);
//        int start_time = time;
//
//        for (int t = 0; t < exec_time; t++) {
//            // Check for Q1 arrivals (preemption)
//            checkArrivals(time);
//            if (!Q1.empty() && t > 0) {
//                // Preempted by Q1
//                addToGantt(processes[idx].pid, start_time, time);
//                Q2.push(idx);  // Put back in Q2
//                return idx;
//            }
//
//            processes[idx].remaining--;
//            time++;
//        }
//
//        addToGantt(processes[idx].pid, start_time, time);
//
//        if (processes[idx].remaining > 0) {
//            Q2.push(idx);  // Not done, back to Q2
//        }
//        else {
//            processes[idx].completion = time;
//        }
//
//        return idx;
//    }
//
//    int executeFCFS(int time) {
//        if (Q3.empty()) return -1;
//
//        int idx = Q3.front();
//        Q3.pop();
//
//        // Execute until completion
//        int exec_time = processes[idx].remaining;
//        int start_time = time;
//
//        for (int t = 0; t < exec_time; t++) {
//            // Check for higher priority arrivals (preemption)
//            checkArrivals(time);
//            if ((!Q1.empty() || !Q2.empty()) && t > 0) {
//                // Preempted
//                addToGantt(processes[idx].pid, start_time, time);
//                Q3.push(idx);
//                return idx;
//            }
//
//            processes[idx].remaining--;
//            time++;
//        }
//
//        addToGantt(processes[idx].pid, start_time, time);
//        processes[idx].completion = time;
//
//        return idx;
//    }
//
//    bool allDone() {
//        for (int i = 0; i < n; i++) {
//            if (processes[i].remaining > 0) return false;
//        }
//        return true;
//    }
//
//public:
//    MLQScheduler(vector<Process>& procs) : processes(procs) {
//        n = processes.size();
//    }
//
//    void simulate() {
//        printProcessTable();
//
//        cout << "=== MLQ SCHEDULING SIMULATION ===\n";
//        cout << "Q1: SRTF (Preemptive) | Q2: Round Robin (TQ=" << TIME_QUANTUM
//            << ") | Q3: FCFS\n";
//        cout << "Priority: Q1 > Q2 > Q3\n\n";
//
//        int time = 0;
//
//        while (!allDone()) {
//            // Check which processes arrived at this time
//            checkArrivals(time);
//
//            // Execute from highest priority queue
//            if (!Q1.empty()) {
//                executeSRTF(time);
//                time++;
//            }
//            else if (!Q2.empty()) {
//                int idx = Q2.front();
//                Q2.pop();
//
//                int exec_time = min(TIME_QUANTUM, processes[idx].remaining);
//                addToGantt(processes[idx].pid, time, time + exec_time);
//
//                processes[idx].remaining -= exec_time;
//                time += exec_time;
//
//                if (processes[idx].remaining > 0) {
//                    Q2.push(idx);
//                }
//                else {
//                    processes[idx].completion = time;
//                }
//            }
//            else if (!Q3.empty()) {
//                int idx = Q3.front();
//                Q3.pop();
//
//                int exec_time = processes[idx].remaining;
//                addToGantt(processes[idx].pid, time, time + exec_time);
//
//                processes[idx].remaining = 0;
//                time += exec_time;
//                processes[idx].completion = time;
//            }
//            else {
//                // CPU idle
//                time++;
//            }
//
//            if (time > 1000) {
//                cout << "ERROR: Infinite loop detected!\n";
//                break;
//            }
//        }
//
//        calculateMetrics();
//        printGantt();
//        printResults();
//    }
//
//    void calculateMetrics() {
//        for (int i = 0; i < n; i++) {
//            processes[i].turnaround = processes[i].completion - processes[i].arrival;
//            processes[i].waiting = processes[i].turnaround - processes[i].burst;
//        }
//    }
//
//    void printGantt() {
//        cout << "\n=== GANTT CHART ===\n";
//        cout << string(70, '-') << endl;
//
//        int count = 0;
//        for (auto& entry : gantt) {
//            cout << entry.first << " (" << entry.second.first << "-"
//                << entry.second.second << ") | ";
//            count++;
//            if (count % 5 == 0) cout << endl;
//        }
//
//        cout << "\n" << string(70, '-') << endl;
//    }
//
//    void printResults() {
//        cout << "\n=== FINAL RESULTS ===\n";
//        cout << left << setw(8) << "PID"
//            << setw(15) << "Type"
//            << setw(10) << "Arrival"
//            << setw(10) << "Burst"
//            << setw(12) << "Completion"
//            << setw(12) << "Turnaround"
//            << setw(10) << "Waiting" << endl;
//
//        double total_tat = 0, total_wt = 0;
//
//        for (int i = 0; i < n; i++) {
//            total_tat += processes[i].turnaround;
//            total_wt += processes[i].waiting;
//
//            cout << left << setw(8) << processes[i].pid
//                << setw(15) << processes[i].type
//                << setw(10) << processes[i].arrival
//                << setw(10) << processes[i].burst
//                << setw(12) << processes[i].completion
//                << setw(12) << processes[i].turnaround
//                << setw(10) << processes[i].waiting << endl;
//        }
//
//        cout << fixed << setprecision(2);
//        cout << "\nAverage Turnaround Time: " << total_tat / n << endl;
//        cout << "Average Waiting Time   : " << total_wt / n << endl;
//    }
//};
//
//int main() {
//    vector<Process> processes = {
//        {"P1", "System", 0, 7, 1},
//        {"P2", "Interactive", 1, 3, 2},
//        {"P3", "Background", 2, 18, 3},
//        {"P4", "System", 2, 5, 1},
//        {"P5", "Interactive", 4, 9, 2},
//        {"P6", "Background", 5, 11, 3},
//        {"P7", "System", 6, 4, 1},
//        {"P8", "Interactive", 7, 6, 2},
//        {"P9", "Background", 8, 14, 3},
//        {"P10", "Interactive", 9, 2, 2}
//    };
//
//    MLQScheduler scheduler(processes);
//    scheduler.simulate();
//
//    return 0;
//}