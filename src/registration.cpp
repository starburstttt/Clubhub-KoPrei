// SPDX-License-Identifier: MIT
// Copyright (c) 2026 KoPrei, ITC Club Hub contributors
#include "clubhub/registration.hpp"

#include <utility>
#include "clubhub/registration_rules.hpp"
#include "clubhub/CancellationPolicy.hpp"
#include "clubhub/registration_service.hpp"

namespace clubhub {

Registration::Registration(std::string id, std::string eventId,
                           std::string studentId,
                           std::chrono::sys_seconds registeredAt)
    : id_(std::move(id)),
      eventId_(std::move(eventId)),
      studentId_(std::move(studentId)),
      registeredAt_(registeredAt) {}

void Registration::cancel(std::chrono::sys_seconds now,
                          std::chrono::sys_seconds eventStart) {
    if (!canCancel(now, eventStart)) {
        throw RegistrationError("Cancellation closes 24 hours before the start");
    }
    try {
        status_ = next(status_, Trigger::Cancel);
    } catch (const IllegalTransition&) {
        throw RegistrationError("This registration cannot be cancelled");
    }
}

void Registration::checkIn() {
    try {
        status_ = next(status_, Trigger::CheckIn);
    } catch (const IllegalTransition&) {
        throw RegistrationError("Only a registered student can check in");
    }
}

} // namespace clubhub
