#pragma once
#include <cstdint>
#include <functional>
#include <queue>
#include <vector>

namespace chronos {
struct ScheduledEvent {
    uint64_t deliver_at_ms;
    uint64_t seq_id;
    std::function<void()> callback;

    bool operator>(const ScheduledEvent& other) const {
        if (deliver_at_ms != other.deliver_at_ms) {
            return deliver_at_ms > other.deliver_at_ms;
        }
        return seq_id > other.seq_id;
    }
};

class EventLoop {
public:
    uint64_t now_ms() const { return current_time_ms_; }
    
    void schedule_after(uint64_t delay_ms, std::function<void()> fn) {
        queue_.push(ScheduledEvent{
            current_time_ms_ + delay_ms,
            next_seq_id_++,
            std::move(fn)
        });
    }

    void run(uint64_t max_time_ms = 10000) {
        while (!queue_.empty()) {
            ScheduledEvent ev = queue_.top();
            if (ev.deliver_at_ms > max_time_ms) {
                break;
            }
            queue_.pop();
            current_time_ms_ = ev.deliver_at_ms;
            ev.callback();
        }
    }

    void reset() {
        while (!queue_.empty()) queue_.pop();
        current_time_ms_ = 0;
        next_seq_id_ = 0;
    }

private:
    uint64_t current_time_ms_ = 0;
    uint64_t next_seq_id_ = 0;
    std::priority_queue<
        ScheduledEvent,
        std::vector<ScheduledEvent>,
        std::greater<ScheduledEvent>
    > queue_;
};

}