// SPDX-License-Identifier: MIT
// Copyright (c) 2026 KoPrei, ITC Club Hub contributors
#include "clubhub/club.hpp"

#include <stdexcept>
#include <utility>

namespace clubhub {

Club::Club(std::string id, std::string name, std::string description)
    : id_(std::move(id)),
      name_(std::move(name)),
      description_(std::move(description)) {}

void Club::approve() { status_ = ClubStatus::Approved; }

void Club::publish(Event e) {
    if (status_ != ClubStatus::Approved) {
        throw std::logic_error("Only approved clubs can publish events");
    }
    events_.push_back(std::move(e));
}

} // namespace clubhub