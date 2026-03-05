#include <iostream>
#include <vector>
#include <windows.h> // Native Windows Threads
#include "../include/mab_agent.hpp"

// The data packet we send into each thread
struct ThreadData {
    Agent* agent;
    int iterations;
};

// Native Windows Thread execution function
DWORD WINAPI hammer_agent(LPVOID lpParam) {
    ThreadData* data = static_cast<ThreadData*>(lpParam);
    
    for(int i = 0; i < data->iterations; ++i) {
        // Frantically selecting and updating to force a race condition
        int arm = data->agent->select_action();
        data->agent->update_reward(arm, 1.0); 
    }
    return 0;
}

int main() {
    std::cout << "=========================================\n";
    std::cout << "   MAB Concurrency & Thread-Safety Test  \n";
    std::cout << "=========================================\n";
    
    const int NUM_THREADS = 10;
    const int ITERATIONS_PER_THREAD = 10000;
    const int EXPECTED_TOTAL = NUM_THREADS * ITERATIONS_PER_THREAD;

    // Testing our UCB1 agent
    UCB1 agent(5, 2.0); 
    ThreadData tData = { &agent, ITERATIONS_PER_THREAD };

    HANDLE thread_handles[NUM_THREADS];

    std::cout << "[INFO] Spawning " << NUM_THREADS << " native Win32 threads...\n";
    std::cout << "[INFO] Each thread firing " << ITERATIONS_PER_THREAD << " simultaneous requests.\n";
    std::cout << "[INFO] Target total pulls: " << EXPECTED_TOTAL << "\n\n";

    // Unleash the threads
    for(int i = 0; i < NUM_THREADS; ++i) {
        thread_handles[i] = CreateThread(NULL, 0, hammer_agent, &tData, 0, NULL);
    }

    // Wait for all threads to finish their chaos
    WaitForMultipleObjects(NUM_THREADS, thread_handles, TRUE, INFINITE);

    // Clean up OS resources
    for(int i = 0; i < NUM_THREADS; ++i) {
        CloseHandle(thread_handles[i]);
    }

    // The Moment of Truth (Using a quick inline sum since we didn't add a getter)
    // We briefly subclass to peek at the protected variables just for the test
    class TestAgent : public UCB1 {
    public:
        TestAgent(int arms) : UCB1(arms) {}
        int get_total() {
            int total = 0;
            for(int count : pull_counts) total += count;
            return total;
        }
    };
    
    int actual_total = reinterpret_cast<TestAgent*>(&agent)->get_total();
    
    std::cout << "--> Actual total pulls recorded: " << actual_total << "\n\n";
    
    if (actual_total == EXPECTED_TOTAL) {
        std::cout << "[PASS] Win32 CRITICAL_SECTION locks hold perfectly!\n";
        std::cout << "[PASS] Zero data corruption detected under high concurrent load.\n";
    } else {
        std::cout << "[FAIL] Race condition detected! Data was overwritten.\n";
    }

    return 0;
}