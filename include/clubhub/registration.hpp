// SPDX-License-Identifier: MIT
// Copyright (c) 2026 KoPrei, ITC Club Hub contributors
#pragma once

#include <string>
#include "clubhub/event.hpp"

namespace clubhub {

enum class RegistrationStatus { Registered, CheckedIn, Cancelled };

struct Registration {
    std::string studentId;
    std::string eventId;
    TimePoint registeredAt;
    RegistrationStatus status = RegistrationStatus::Registered;
};

} // namespace clubhub