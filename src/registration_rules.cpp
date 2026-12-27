// SPDX-License-Identifier: MIT
// Copyright (c) 2026 KoPrei, ITC Club Hub contributors
#include "clubhub/registration_rules.hpp"

#include <string>

namespace clubhub {

namespace {

[[noreturn]] void reject(RegistrationStatus from) {
    throw IllegalTransition("Illegal transition from " +
                            std::string(toString(from)));
}

} // namespace

std::string_view toString(RegistrationStatus s) {
    switch (s) {
    case RegistrationStatus::Registered: return "Registered";
    case RegistrationStatus::Cancelled:  return "Cancelled";
    case RegistrationStatus::CheckedIn:  return "CheckedIn";
    case RegistrationStatus::Waitlisted: return "Waitlisted";
    }
    return "Unknown";
}

RegistrationStatus next(RegistrationStatus from, Trigger t) {
    switch (from) {
    case RegistrationStatus::Registered:
        if (t == Trigger::Cancel) return RegistrationStatus::Cancelled;
        if (t == Trigger::CheckIn) return RegistrationStatus::CheckedIn;
        break;
    case RegistrationStatus::Waitlisted:
        if (t == Trigger::SeatFreed) return RegistrationStatus::Registered;
        if (t == Trigger::Cancel) return RegistrationStatus::Cancelled;
        break;
    case RegistrationStatus::Cancelled:
    case RegistrationStatus::CheckedIn:
        break;
    }
    reject(from);
}

} // namespace clubhub