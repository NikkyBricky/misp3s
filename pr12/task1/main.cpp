#include <atomic>
#include <chrono>
#include <iostream>
#include <stddef.h>
#include <string>
#include <thread>

int main() {
    constexpr size_t taskCount = 3;
    constexpr size_t stepsPerTask = 20;
    constexpr size_t totalSteps = taskCount * stepsPerTask;
    constexpr size_t barWidth = 20;
    std::atomic<size_t> completed{0};

    std::thread worker([&completed](){
        for (size_t task = 0; task < taskCount; ++task){
            for (size_t i = 0; i < stepsPerTask; ++i){
                std::this_thread::sleep_for(std::chrono::milliseconds(60));
                completed.fetch_add(1);
            }
        }
    });

    while (true){
        size_t steps = completed.load();
        size_t percent = steps * 100 / totalSteps;
        size_t filled = steps * barWidth / totalSteps;
        std::cout << "\rTasks: " << steps / stepsPerTask << '/' << taskCount
                  << " [" << std::string(filled, '#') << std::string(barWidth - filled, ' ')
                  << "] " << percent << '%' << std::flush;

        if (steps == totalSteps){
            break;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }

    worker.join();
    std::cout << '\n';
}
