// SPDX-License-Identifier: MIT
// Copyright (c) 2026 KoPrei, ITC Club Hub contributors
#pragma once

#include <chrono>
#include <stdexcept>
#include <string>

namespace clubhub {

enum class RegistrationStatus { Registered, Cancelled, CheckedIn, Waitlisted };

// Thrown when a business rule (BR-01..BR-05) rejects an operation.
class RegistrationError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class Registration {
public:
    Registration(std::string id, std::string eventId, std::string studentId,
                 std::chrono::sys_seconds registeredAt);

    // BR-03: throws RegistrationError less than 24 hours before the start.
    void cancel(std::chrono::sys_seconds now,
                std::chrono::sys_seconds eventStart);
    void checkIn();

    const std::string& id() const noexcept { return id_; }
    const std::string& eventId() const noexcept { return eventId_; }
    const std::string& studentId() const noexcept { return studentId_; }
    RegistrationStatus status() const noexcept { return status_; }
    std::chrono::sys_seconds registeredAt() const noexcept {
        return registeredAt_;
    }

private:
    std::string id_;
    std::string eventId_;     // association: Registration "0..*" -- "1" Event
    std::string studentId_;   // association: Registration "0..*" -- "1" Student
    RegistrationStatus status_ = RegistrationStatus::Registered;
    std::chrono::sys_seconds registeredAt_;
};

} // namespace clubhub