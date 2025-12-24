#include <iostream>
#include <vector>
#include <string>
#include <sstream>

using namespace std;

class BankersAlgorithm {
private:
    int numResources;
    int numProcesses;
    vector<int> available;
    vector<vector<int>> max;
    vector<vector<int>> allocation;
    vector<vector<int>> need;

public:
    void readInput() {
        string line, token;
        
        // Read number of resources
        getline(cin, line);
        stringstream ss1(line);
        ss1 >> token >> numResources;
        
        // Read number of processes
        getline(cin, line);
        stringstream ss2(line);
        ss2 >> token >> numProcesses;
        
        // Initialize vectors
        available.resize(numResources);
        max.resize(numProcesses, vector<int>(numResources));
        allocation.resize(numProcesses, vector<int>(numResources));
        need.resize(numProcesses, vector<int>(numResources));
        
        // Read Available
        getline(cin, line); 
        getline(cin, line);
        stringstream ss3(line);
        for (int i = 0; i < numResources; i++) {
            ss3 >> available[i];
        }
        
        // Read Max
        getline(cin, line); // "Max"
        for (int i = 0; i < numProcesses; i++) {
            getline(cin, line);
            stringstream ss(line);
            for (int j = 0; j < numResources; j++) {
                ss >> max[i][j];
            }
        }
        
        // Read Allocation
        getline(cin, line);
        for (int i = 0; i < numProcesses; i++) {
            getline(cin, line);
            stringstream ss(line);
            for (int j = 0; j < numResources; j++) {
                ss >> allocation[i][j];
            }
        }
        
        // Calculate Need matrix
        calculateNeed();
    }
    
    void calculateNeed() {
        for (int i = 0; i < numProcesses; i++) {
            for (int j = 0; j < numResources; j++) {
                need[i][j] = max[i][j] - allocation[i][j];
            }
        }
    }
    
    bool isSafeState(vector<int>& safeSequence) {
        vector<int> work = available;
        vector<bool> finish(numProcesses, false);
        safeSequence.clear();
        
        for (int count = 0; count < numProcesses; count++) {
            int found = -1;
            
            for (int i = 0; i < numProcesses; i++) {
                if (!finish[i]) {
                    bool canFinish = true;
                    for (int j = 0; j < numResources; j++) {
                        if (need[i][j] > work[j]) {
                            canFinish = false;
                            break;
                        }
                    }
                    
                    if (canFinish) {
                        found = i;
                        break;
                    }
                }
            }
            
            if (found == -1) {
                return false; // No process can be completed
            }
            
            // Add resources back to work
            for (int j = 0; j < numResources; j++) {
                work[j] += allocation[found][j];
            }
            
            finish[found] = true;
            safeSequence.push_back(found);
        }
        
        return true;
    }
    
    void printNeed() {
        cout << "New Need" << endl;
        for (int i = 0; i < numProcesses; i++) {
            for (int j = 0; j < numResources; j++) {
                cout << need[i][j];
                if (j < numResources - 1) cout << " ";
            }
            cout << endl;
        }
    }
    
    bool processRequest(int processId, vector<int>& request) {
        // Check if request is valid
        for (int i = 0; i < numResources; i++) {
            if (request[i] > need[processId][i]) {
                cout << "Error: Process has exceeded its maximum claim." << endl;
                return false;
            }
            if (request[i] > available[i]) {
                cout << "Error: Resources are not available." << endl;
                return false;
            }
        }
        
        // Temporarily allocate resources
        vector<int> originalAvailable = available;
        vector<vector<int>> originalAllocation = allocation;
        vector<vector<int>> originalNeed = need;
        
        for (int i = 0; i < numResources; i++) {
            available[i] -= request[i];
            allocation[processId][i] += request[i];
            need[processId][i] -= request[i];
        }
        
        // Print the new need matrix after the request
        printNeed();
        
        // Check if the new state is safe
        vector<int> safeSequence;
        if (isSafeState(safeSequence)) {
            return true;
        } else {
            // Rollback the allocation
            available = originalAvailable;
            allocation = originalAllocation;
            need = originalNeed;
            return false;
        }
    }
    
    void runBankersAlgorithm() {
        readInput();
        
        // Check initial safe state
        vector<int> safeSequence;
        if (!isSafeState(safeSequence)) {
            cout << "The current system is in unsafe state." << endl;
            return;
        }
        
        // Process any pending requests
        string line;
        while (getline(cin, line) && !line.empty()) {
            stringstream ss(line);
            string processStr;
            ss >> processStr;
            
            if (processStr[0] == 'P') {
                int processId = stoi(processStr.substr(1));
                vector<int> request(numResources);
                
                for (int i = 0; i < numResources; i++) {
                    ss >> request[i];
                }
                
                cout << "Before granting the request of P" << processId << ", the system is in safe state." << endl;
                cout << "Simulating granting P" << processId << "'s request." << endl;
                
                if (processRequest(processId, request)) {
                    cout << "P" << processId << "'s request can be granted. The system will be in safe state." << endl;
                } else {
                    cout << "P" << processId << "'s request cannot be granted. The system will be in unsafe state." << endl;
                }
            }
        }
    }
};

int main() {
    BankersAlgorithm banker;
    banker.runBankersAlgorithm();
    return 0;
}

/*
The solution implements the Banker’s algorithm for deadlock avoidance by simulating 
resource allocation and verifying system safety at each step. The program reads all system state 
information from redirected input: the number of resources and processes, the available vector, each 
process’s maximum demand, and the current allocation matrix. From this, it computes the Need matrix 
by subtracting each process’s allocation from its maximum requirement.The implementation follows 
the two core parts of the Banker’s algorithm. The Safety Algorithm checks whether the 
current system state is safe by determining if there exists an order in which all 
processes can finish while receiving the resources they need. The Resource Request 
Algorithm handles incoming requests by validating that the request does not exceed 
the process’s remaining need or the system’s available resources. If the request is valid, the 
program temporarily allocates the resources, updates the Need matrix, and reruns the safety check. If the
state remains safe, the request is approved; if the system becomes unsafe, the allocation is rolled back.
The program also detects when the system is already in an unsafe state before considering any requests. 
It correctly identifies which process is issuing a request and prints the messages. Overall, the program
ensures that the system never enters a deadlock situation by allowing only those allocations that 
keep the system in a safe state.
*/