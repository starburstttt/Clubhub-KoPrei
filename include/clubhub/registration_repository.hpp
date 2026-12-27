// SPDX-License-Identifier: MIT
// Copyright (c) 2026 KoPrei, ITC Club Hub contributors
#pragma once

#include <optional>
#include <string>
#include "clubhub/registration.hpp"

namespace clubhub {

class RegistrationRepository {
public:
    // Active means not Cancelled. Empty when there is none.
    std::optional<Registration> findActive(const std::string& studentId,
                                           const std::string& eventId) const;
    int countActive(const std::string& eventId) const;
    void save(const Registration& registration);
};

} // namespace clubhub