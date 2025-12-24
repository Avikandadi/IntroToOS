#include <iostream>
#include <queue>
#include <vector>
#include <string>
#include <algorithm>
#include <set>

// Define the PCB structure (YOU MUST IMPLEMENT THIS)
struct PCB {
    // TODO: Add fields: pid, state, pc, total_work
    int pid;            // Process ID
    int pc;             // Program counter (work done)
    int total_work;    // Total work required
    std::string state;  // Process state: "READY", "RUNNING", "TERMINATED"
    // TODO: Add constructor PCB
    PCB(int pid_, int work_)
        : pid(pid_), pc(0), total_work(work_), state("READY") {}
};

// Print states of all processes, sorted by PID (PROVIDED - DO NOT MODIFY)
void printProcessStates(const std::vector<PCB>& pcbs, int timeSlice) {
    std::cout << "Interrupt " << timeSlice << ":" << std::endl;
    std::vector<PCB> sorted_pcbs = pcbs;
    std::sort(sorted_pcbs.begin(), sorted_pcbs.end(), 
              [](const PCB& a, const PCB& b) { return a.pid < b.pid; });
    for (const PCB& pcb : sorted_pcbs) {
        std::cout << "PID " << pcb.pid << ": " << pcb.state  << ", at pc " << pcb.pc << std::endl;
    }
    std::cout << std::flush;
}

// Kernel simulator (YOU MUST IMPLEMENT THIS)
void kernelSimulator(std::vector<PCB>& pcbs, int timeQuantum) {
    std::queue<int> ready;                  // indices into pcbs
    for (int i = 0; i < (int)pcbs.size(); ++i) 
        ready.push(i);

    int interrupt = 1;

    while (!ready.empty()) {
        // 1) Reset all non-terminated to Ready
        for (auto& p : pcbs) {
            if (p.state != "Terminated") p.state = "Ready";
        }

        // 2) Pick the next process
        int idx = ready.front();
        PCB& cur = pcbs[idx];

        // 3) Run it for up to timeQuantum
        int remaining = cur.total_work - cur.pc;
        int slice = std::min(timeQuantum, remaining);
        cur.pc += slice;

        // 4) Set state for printing at this interrupt boundary
        if (cur.pc >= cur.total_work) {
            cur.state = "Terminated";
        } else {
            cur.state = "Running";
        }

        // 5) Print after the slice, before the requeue/switch
        printProcessStates(pcbs, interrupt++);

        // 6) Context switch after printing
        ready.pop();
        if (cur.state != "Terminated") {
            cur.state = "Ready";       // running -> ready
            ready.push(idx);           // rotate to back
        }
    }
}
    



int main() {
    // Read from standard input via redirection (PROVIDED)
    int numProcesses;
    if (!(std::cin >> numProcesses)) {
        std::cerr << "Error: Invalid input for number of processes" << std::endl;
        return 1;
    }
    if (numProcesses <= 0) {
        std::cerr << "Error: Invalid number of processes" << std::endl;
        return 1;
    }
    
    std::vector<PCB> pcbs;
    std::set<int> pids; // Track unique PIDs
    for (int i = 0; i < numProcesses; ++i) {
        int pid, work;
        if (!(std::cin >> pid >> work)) {
            std::cerr << "Error: Invalid input format for process data" << std::endl;
            return 1;
        }
        if (work <= 0) {
            std::cerr << "Error: Invalid work units for PID " << pid << std::endl;
            return 1;
        }
        if (pids.count(pid) > 0) {
            std::cerr << "Error: Duplicate PID " << pid << " detected" << std::endl;
            return 1;
        }
        // TODO: Add check for unique PIDs (e.g insert pid into the set pids)
        pids.insert(pid);
        // TODO: Create PCB and add to pcbs (e.g., pcbs.emplace_back(pid, work))
        pcbs.emplace_back(pid, work);
    }
    
    int timeQuantum = 2;
    kernelSimulator(pcbs, timeQuantum);
    
    std::cout << "All processes completed." << std::endl;
    return 0;
}