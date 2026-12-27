// SPDX-License-Identifier: MIT
// Copyright (c) 2026 KoPrei, ITC Club Hub contributors

#pragma once

#include <chrono>
#include <string>
#include <utility>

namespace clubhub {

// Minute precision is enough for club events. Times are ITC local
// time (Asia/Phnom_Penh); this lab does no time-zone conversion.
using TimePoint = std::chrono::sys_time<std::chrono::minutes>;

class Event {
public:
    // Throws std::invalid_argument when a field breaks a rule.
    Event(std::string id, std::string title, TimePoint start,
          std::string location, int capacity);

    // Same rules, with a description.
    Event(std::string id, std::string title, TimePoint start,
          std::string location, int capacity, std::string description)
        : Event(std::move(id), std::move(title), start, std::move(location),
                capacity) {
        description_ = std::move(description);
    }

    const std::string& id() const noexcept { return id_; }
    const std::string& title() const noexcept { return title_; }
    TimePoint start() const noexcept { return start_; }
    const std::string& location() const noexcept { return location_; }
    int capacity() const noexcept { return capacity_; }
    const std::string& description() const noexcept { return description_; }

    // BR-04: events in the past cannot be registered for.
    bool isInPast(std::chrono::sys_seconds now) const noexcept {
        return start_ <= now;
    }

private:
    std::string id_;
    std::string title_;
    TimePoint start_;
    std::string location_;
    int capacity_;
    std::string description_;
};

// "2026-10-14 14:00" -> TimePoint; throws std::invalid_argument
TimePoint parseTimePoint(const std::string& text);

// TimePoint -> "2026-10-14 14:00"
std::string formatTimePoint(TimePoint t);

} // namespace clubhub