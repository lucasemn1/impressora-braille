//
// Created by Lucas Nóbrega on 28/11/26.
//

#include "ProcessUtils.h"

#include <chrono>
#include <thread>

void ProcessUtils::setTimeout(const std::function<void()>& cb, int ms) {
    if (!cb) return;
    if (ms < 0) ms = 0;

    std::thread([cb, ms] {
        std::this_thread::sleep_for(std::chrono::milliseconds(ms));
        cb();
    }).detach();
}