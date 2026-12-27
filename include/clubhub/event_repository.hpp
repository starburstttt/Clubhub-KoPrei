// SPDX-License-Identifier: MIT
// Copyright (c) 2026 KoPrei, ITC Club Hub contributors
#pragma once

#include <optional>
#include <string>
#include "clubhub/event.hpp"

namespace clubhub {

class EventRepository {
public:
    // Empty when no event has this id.
    std::optional<Event> findById(const std::string& eventId) const;
};

} // namespace clubhub