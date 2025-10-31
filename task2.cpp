//#include<iostream>
//#include<queue>
//
//using namespace std;
//
//class Processcontrolboard {
//
//public:
//	int ProcessId,arrivaltime,bursttime,waiting,turnaround,completion,timeexecuted,timeinwaitingqueue;
//	bool IOrequired,interrupt;
//	string Currentstate;
//
//	Processcontrolboard()
//	{
//		ProcessId = 0;
//		arrivaltime = 0;
//		bursttime = 0;
//		IOrequired = 0;
//		interrupt = 0;
//		Currentstate = "NEW";
//		waiting = 0;
//		turnaround = 0;
//		completion = 0;
//		timeexecuted = 0;
//		timeinwaitingqueue = 0;
//	}
//
//	Processcontrolboard(int p, int a, int b, bool io, bool interrupt,int timeexecuted)
//	{
//		ProcessId = p; arrivaltime = a; bursttime = b;
//		this->interrupt = interrupt;
//		IOrequired = io;
//		waiting = 0; turnaround = 0; completion = 0; Currentstate = "New";
//		this->timeexecuted = timeexecuted;
//		timeinwaitingqueue = 0;
//	}
//
//
//};
//
//
//void checkArrivalandpush(Processcontrolboard* data,queue<Processcontrolboard>& ready ,int time) {
//
//	for (int i = 0; i < 4; i++)
//	{
//		if (data[i].arrivaltime == time&&data[i].Currentstate!="Ready")
//		{
//			ready.push(data[i]);
//			data[i].Currentstate = "Ready";
//		}
//	}
//
//}
//
//
//void checkIO(queue<Processcontrolboard>& ready, int time, queue<Processcontrolboard>& waiting)
//{
//
//	if (!ready.empty())
//	{
//		if (ready.front().IOrequired == true)
//		{
//			Processcontrolboard elem = ready.front();
//
//			ready.pop();
//			elem.timeinwaitingqueue = time + 1;
//			elem.Currentstate = "Waiting";
//			elem.IOrequired = false;
//			waiting.push(elem);
//			
//
//		}
//	}
//
//}
//
//void checkTermination(Processcontrolboard* data, queue<Processcontrolboard>& ready, int time)
//{
//	if (!ready.empty())
//	{
//		if (ready.front().timeexecuted == ready.front().bursttime)
//		{
//			cout << "Process Executed for : " << ready.front().bursttime << " And Exited at time : " << time << endl;
//			ready.pop();
//		}
//	}
//
//
//}
//
//void checkInterrupt(queue<Processcontrolboard>& ready, int time, queue<Processcontrolboard>& waiting)
//{
//
//	if (!ready.empty())
//	{
//		if (ready.front().interrupt == true)
//		{
//			Processcontrolboard elem = ready.front();
//
//			ready.pop();
//			elem.timeinwaitingqueue = time + 1;
//			elem.Currentstate = "Waiting";
//			elem.interrupt = false;
//			waiting.push(elem);
//
//		}
//	}
//
//}
//
//void pushwaitingtoready(queue<Processcontrolboard > & ready, int time, queue<Processcontrolboard>& waiting)
//{
//	//in order to pop out the elements from waitingqueue to check the times of all of them , we need to store them in a vector and again push back
//	//to the vector if they are not ready yet to be pushed to ready queue
//	vector<Processcontrolboard>temp;
//
//	
//	while (!waiting.empty())
//	{
//		if (waiting.front().timeinwaitingqueue == time)
//		{
//			waiting.front().Currentstate = "Ready";
//			ready.push(waiting.front());
//			
//		}else
//		{
//			temp.push_back(waiting.front());
//		}
//		waiting.pop();
//	}
//
//	for (int i = 0; i < temp.size(); i++)
//	{
//		waiting.push(temp[i]);
//	}
//
//	
//
//
//}
//
////in order to track the time of a single ready queue process which will help us in finding termination
//void updatetime(queue<Processcontrolboard>& ready)
//{
//
//	if (!ready.empty())
//	{
//		ready.front().timeexecuted++;
//	}
//
//}
//
//void updatewaiting()
//{
//
//}
//
//void Schedule(queue<Processcontrolboard> &ready,queue<Processcontrolboard> &waiting,Processcontrolboard *data)
//{
//
//	int time=0;
//
//	do {
//		checkArrivalandpush(data, ready, time);
//		checkIO( ready, time,waiting);
//		checkInterrupt(ready, time, waiting);
//		checkTermination(data, ready, time);
//
//		pushwaitingtoready(ready, time, waiting);
//
//		time++;
//		updatetime(ready);
//
//	} while (!ready.empty()&&!waiting.empty());
//		
//	
//	
//	
//	
//
//}
//
//
//
//
//int main()
//{	
//	queue<Processcontrolboard> ready;
//	queue<Processcontrolboard> waiting;
//
//	Processcontrolboard dataarray[] = { 
//	{1,0,6,false,false,0},{2,1,5,true,false,0}
//	,{3,3,4,false,true,0},{4,5,7,true,false,0} };
//
//
//	Schedule(ready,waiting,dataarray);
//
//
//}
//
//
//



#include<iostream>
#include<queue>
#include<iomanip>
using namespace std;

// Process Control Block (PCB) class to represent each process
class Processcontrolboard {
public:
	int ProcessId;              // Unique process identifier
	int arrivaltime;            // Time when process enters the system
	int bursttime;              // Total CPU time required for completion
	int waiting;                // Total waiting time in ready queue
	int turnaround;             // Total time from arrival to completion
	int completion;             // Time when process completes execution
	int timeexecuted;           // Amount of CPU time already executed
	int timeinwaitingqueue;     // Time when process should leave waiting queue
	int readyqueueentry;        // Time when process last entered ready queue
	bool IOrequired;            // Flag to indicate if I/O is needed
	bool interrupt;             // Flag to simulate process interruption
	string Currentstate;        // Current state of the process

	// Default constructor
	Processcontrolboard()
	{
		ProcessId = 0;
		arrivaltime = 0;
		bursttime = 0;
		IOrequired = false;
		interrupt = false;
		Currentstate = "NEW";
		waiting = 0;
		turnaround = 0;
		completion = 0;
		timeexecuted = 0;
		timeinwaitingqueue = 0;
		readyqueueentry = 0;
	}

	// Parameterized constructor
	Processcontrolboard(int p, int a, int b, bool io, bool intr)
	{
		ProcessId = p;
		arrivaltime = a;
		bursttime = b;
		interrupt = intr;
		IOrequired = io;
		waiting = 0;
		turnaround = 0;
		completion = 0;
		Currentstate = "NEW";
		timeexecuted = 0;
		timeinwaitingqueue = 0;
		readyqueueentry = 0;
	}

	// Method to display process information
	void displayInfo() {
		cout << "| P" << ProcessId << "  | "
			<< setw(7) << arrivaltime << " | "
			<< setw(5) << bursttime << " | "
			<< setw(7) << waiting << " | "
			<< setw(10) << turnaround << " | "
			<< setw(10) << completion << " |" << endl;
	}
};

// Check if any process has arrived at current time and add to ready queue
void checkArrivalandpush(Processcontrolboard* data, queue<Processcontrolboard>& ready, int time, int size) {
	for (int i = 0; i < size; i++)
	{
		// If process arrives at current time and hasn't been added to ready queue yet
		if (data[i].arrivaltime == time && data[i].Currentstate == "NEW")
		{
			cout << "Process P" << data[i].ProcessId << " has arrived ~> State: NEW ~> READY" << endl;
			data[i].Currentstate = "Ready";
			data[i].readyqueueentry = time;  // Record when it entered ready queue
			ready.push(data[i]);
		}
	}
}

// Check if the running process requires I/O and move it to waiting queue
// This happens IMMEDIATELY when process is selected (before execution in that time unit)
void checkIO(queue<Processcontrolboard>& ready, int time, queue<Processcontrolboard>& waiting)
{
	if (!ready.empty())
	{
		// If process at front requires I/O and hasn't executed yet in this selection
		if (ready.front().IOrequired == true)
		{
			Processcontrolboard elem = ready.front();
			ready.pop();

			cout << "Process P" << elem.ProcessId << " requested I/O ~> State: WAITING" << endl;

			elem.timeinwaitingqueue = time + 1;  // I/O will complete in next time unit
			elem.Currentstate = "Waiting";
			elem.IOrequired = false;  // I/O will be handled only once
			waiting.push(elem);
		}
	}
}

// Check if the running process has completed its execution
void checkTermination(Processcontrolboard* data, queue<Processcontrolboard>& ready, int time, int size)
{
	if (!ready.empty())
	{
		// If process has executed for its full burst time
		if (ready.front().timeexecuted >= ready.front().bursttime)
		{
			Processcontrolboard elem = ready.front();

			cout << "Process P" << elem.ProcessId << " executed successfully ~> State: TERMINATED" << endl;

			// Update the original data array with completion metrics
			for (int i = 0; i < size; i++)
			{
				if (data[i].ProcessId == elem.ProcessId)
				{
					data[i].Currentstate = "Terminated";
					data[i].completion = time;
					data[i].turnaround = time - data[i].arrivaltime;
					data[i].waiting = data[i].turnaround - data[i].bursttime;
					break;
				}
			}

			ready.pop();
		}
	}
}

// Check if the running process encounters an interrupt
// This happens IMMEDIATELY when process is selected (before execution in that time unit)
void checkInterrupt(queue<Processcontrolboard>& ready, int time, queue<Processcontrolboard>& waiting)
{
	if (!ready.empty())
	{
		// If process has an interrupt flag set
		if (ready.front().interrupt == true)
		{
			Processcontrolboard elem = ready.front();
			ready.pop();

			cout << "Process P" << elem.ProcessId << " interrupted ~> State: WAITING" << endl;

			elem.timeinwaitingqueue = time + 1;  // Interrupt handled in next time unit
			elem.Currentstate = "Waiting";
			elem.interrupt = false;  // Interrupt will be handled only once
			waiting.push(elem);
		}
	}
}

// Move processes from waiting queue back to ready queue after I/O completion
void pushwaitingtoready(queue<Processcontrolboard>& ready, int time, queue<Processcontrolboard>& waiting)
{
	// Temporary vector to store processes that are still waiting
	vector<Processcontrolboard> temp;

	while (!waiting.empty())
	{
		// If I/O or interrupt handling is complete
		if (waiting.front().timeinwaitingqueue == time)
		{
			Processcontrolboard elem = waiting.front();
			elem.Currentstate = "Ready";
			elem.readyqueueentry = time;  // Record re-entry time to ready queue

			cout << "Process P" << elem.ProcessId << " completed I/O ~> State: READY" << endl;

			ready.push(elem);
		}
		else
		{
			// Process still needs more time in waiting queue
			temp.push_back(waiting.front());
		}
		waiting.pop();
	}

	// Push back processes that are still waiting
	for (int i = 0; i < temp.size(); i++)
	{
		waiting.push(temp[i]);
	}
}

// Update execution time of the currently running process
// This simulates the process executing for 1 time unit
void updatetime(queue<Processcontrolboard>& ready)
{
	if (!ready.empty())
	{
		ready.front().timeexecuted++;  // Increment time executed by 1 unit
	}
}

// Display the currently running process
void displayRunning(queue<Processcontrolboard>& ready)
{
	if (!ready.empty())
	{
		cout << "Process P" << ready.front().ProcessId << " selected by CPU ~> State: RUNNING" << endl;
	}
}

// Main scheduling function implementing FCFS algorithm
void Schedule(queue<Processcontrolboard>& ready, queue<Processcontrolboard>& waiting, Processcontrolboard* data, int size)
{
	int time = 0;  // Simulation time starts at 0

	cout << "------------------------------------------------------------" << endl;
	cout << "Process State Transitions and Queue Management in OS" << endl;
	cout << "(Using FCFS Scheduling Algorithm)" << endl;
	cout << "------------------------------------------------------------\n" << endl;

	// Continue simulation until all processes are terminated
	while (true)
	{
		// Step 1: Check for new process arrivals and add to ready queue
		checkArrivalandpush(data, ready, time, size);

		// Step 2: Move processes from waiting to ready queue after I/O completion
		// (Do this BEFORE selecting next process to run)
		pushwaitingtoready(ready, time, waiting);

		// Step 3: Display currently running process (if any)
		if (!ready.empty())
		{
			displayRunning(ready);

			// Step 4: Check if running process requires I/O (happens immediately)
			checkIO(ready, time, waiting);

			// Step 5: Check if running process encounters interrupt (happens immediately)
			checkInterrupt(ready, time, waiting);

			// Step 6: Execute current process for 1 time unit (only if still in ready queue)
			updatetime(ready);

			// Step 7: Increment time BEFORE checking termination
			time++;

			// Step 8: Check if running process has completed execution
			checkTermination(data, ready, time, size);
		}
		else
		{
			// No process in ready queue, just advance time
			time++;
		}

		// Check if all processes have terminated
		bool allTerminated = true;
		for (int i = 0; i < size; i++)
		{
			if (data[i].Currentstate != "Terminated")
			{
				allTerminated = false;
				break;
			}
		}

		// Exit loop if all processes are done
		if (allTerminated && ready.empty() && waiting.empty())
		{
			break;
		}
	}

	cout << "\nAll processes have finished execution!" << endl;
}

// Display process summary and calculate average metrics
void displaySummary(Processcontrolboard* data, int size)
{
	cout << "------------------------------------------------------------" << endl;
	cout << "Process Summary:" << endl;
	cout << "------------------------------------------------------------" << endl;
	cout << "| PID | Arrival | Burst | Waiting | Turnaround | Completion |" << endl;
	cout << "------------------------------------------------------------" << endl;

	double totalWaiting = 0;
	double totalTurnaround = 0;

	for (int i = 0; i < size; i++)
	{
		data[i].displayInfo();
		totalWaiting += data[i].waiting;
		totalTurnaround += data[i].turnaround;
	}

	cout << "------------------------------------------------------------" << endl;
	cout << fixed << setprecision(1);
	cout << "Average Waiting Time = " << (totalWaiting / size) << " units" << endl;
	cout << "Average Turnaround Time = " << (totalTurnaround / size) << " units" << endl;
	cout << "------------------------------------------------------------" << endl;
	cout << "Simulation Completed Successfully." << endl;
	cout << "------------------------------------------------------------" << endl;
}

int main()
{
	queue<Processcontrolboard> ready;     // Ready queue for processes waiting for CPU
	queue<Processcontrolboard> waiting;   // Waiting queue for processes doing I/O

	// Initialize process data as per assignment requirements
	// Format: ProcessID, ArrivalTime, BurstTime, IOrequired, Interrupt
	Processcontrolboard dataarray[] = {
		Processcontrolboard(1, 0, 6, false, false),  // P1: No I/O, No Interrupt
		Processcontrolboard(2, 1, 5, true, false),   // P2: I/O required, No Interrupt
		Processcontrolboard(3, 3, 4, false, true),   // P3: No I/O, Interrupt
		Processcontrolboard(4, 5, 7, true, false)    // P4: I/O required, No Interrupt
	};

	int size = 4;  // Number of processes

	// Run the FCFS scheduler
	Schedule(ready, waiting, dataarray, size);

	// Display final summary with metrics
	displaySummary(dataarray, size);

	return 0;
}