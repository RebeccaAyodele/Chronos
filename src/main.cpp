#include <iostream>
#include "event_loop.hpp"

int main() {
    chronos::EventLoop loop;
    bool heartbeat_received = false;

    loop.schedule_after(10, [&]() {
        std::cout << "[t=" << loop.now_ms() << "ms] Server 1 sends heartbeat (delayed +150ms)\n";
        loop.schedule_after(150, [&]() {
            heartbeat_received = true;
            std::cout << "[t=" << loop.now_ms() << "ms] Heartbeat finally arrived at Server 2\n";
        });
    });

    loop.schedule_after(100, [&]() {
        if (!heartbeat_received) {
            std::cout << "[t=" << loop.now_ms() << "ms] TIMEOUT! Server 2 takes over -> SPLIT-BRAIN!\n";
        }
    });
    loop.run();
    return 0;
}