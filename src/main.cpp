#include <iostream>
#include <thread>
#include <chrono>
#include "process_lib.h"

int main() {
    ProcessRunner proc;
    std::string cmd;

#ifdef _WIN32
    cmd = "ping -n 10 127.0.0.1";
#else
    cmd = "ping -c 10 127.0.0.1";
#endif

    std::cout << "[Parent] Launching background process..." << std::endl;

    if (proc.start(cmd)) {

        for (int i = 0; i < 5; ++i) {
            std::cout << "[Parent] main work... " << (i + 1) << std::endl; 
            std::this_thread::sleep_for(std::chrono::milliseconds(700));
        }

        std::cout << "[Parent] Work done. Now waiting for child..." << std::endl;

        int exitCode = proc.wait();
        std::cout << "[Parent] Child finished with code: " << exitCode << std::endl;
    } else {
        std::cerr << "[Parent] Failed to start." << std::endl;
    }

    return 0;
}