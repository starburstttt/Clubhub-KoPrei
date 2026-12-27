// SPDX-License-Identifier: MIT
// Copyright (c) 2026 KoPrei, ITC Club Hub contributors
#pragma once

#include <stdexcept>
#include <string>
#include "clubhub/event_repository.hpp"
#include "clubhub/registration_repository.hpp"

namespace clubhub {

class RegistrationError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class RegistrationService {
public:
    RegistrationService(EventRepository& events,
                        RegistrationRepository& registrations);

    // Throws RegistrationError when the student is already registered (BR-02)
    // or the event is full (BR-01).
    Registration registerStudent(const std::string& studentId,
                                 const std::string& eventId, TimePoint now);

private:
    EventRepository& events_;
    RegistrationRepository& registrations_;
};

} // namespace clubhub