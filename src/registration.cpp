// SPDX-License-Identifier: MIT
// Copyright (c) 2026 KoPrei, ITC Club Hub contributors
#include "clubhub/registration.hpp"

#include <utility>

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
    if (status_ != RegistrationStatus::Registered &&
        status_ != RegistrationStatus::Waitlisted) {
        throw RegistrationError("This registration cannot be cancelled");
    }
    status_ = RegistrationStatus::Cancelled;
}

void Registration::checkIn() {
    if (status_ != RegistrationStatus::Registered) {
        throw RegistrationError("Only a registered student can check in");
    }
    status_ = RegistrationStatus::CheckedIn;
}

} // namespace clubhub