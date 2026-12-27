# Lab-06 Task 3: consistency between diagram and code

Diagram: "Club Hub domain classes" on gicitc.com, version Lab-06 v1.0.
All code is in namespace `clubhub`.

## Diagram to code

| Diagram element | C++ | OK |
|---|---|---|
| class Club | include/clubhub/club.hpp | ✓ |
| Club -id: string | Club::id_ | ✓ |
| Club -name: string | Club::name_ | ✓ |
| Club -description: string | Club::description_ | ✓ |
| Club -status: ClubStatus | Club::status_ | ✓ |
| Club +approve(): void | Club::approve() | ✓ |
| Club +publish(e: Event): void | Club::publish(Event e), BR-05 | ✓ |
| class Event | include/clubhub/event.hpp | ✓ |
| Event -id: string | Event::id_ | ✓ |
| Event -title: string | Event::title_ | ✓ |
| Event -start: TimePoint | Event::start_ | ✓ |
| Event -location: string | Event::location_ | ✓ |
| Event -capacity: int | Event::capacity_ | ✓ |
| Event -description: string | Event::description_ | ✓ |
| Event +isInPast(now: sys_seconds): bool | Event::isInPast(), BR-04 | ✓ |
| class Student | include/clubhub/student.hpp | ✓ |
| Student -id: string | Student::id_ | ✓ |
| Student -name: string | Student::name_ | ✓ |
| Student -email: string | Student::email_ | ✓ |
| Student -phone: string [0..1] | Student::phone_ (std::optional) | ✓ |
| Student -remindByEmail: bool | Student::remindByEmail_ | ✓ |
| Student +giveSmsConsent(phone: string): void | Student::giveSmsConsent() | ✓ |
| Student +withdrawSmsConsent(): void | Student::withdrawSmsConsent() | ✓ |
| Student +setEmailReminders(on: bool): void | Student::setEmailReminders() | ✓ |
| Student +redacted(): string | Student::redacted() | ✓ |
| class Registration | include/clubhub/registration.hpp | ✓ |
| Registration -id: string | Registration::id_ | ✓ |
| Registration -status: RegistrationStatus | Registration::status_ | ✓ |
| Registration -registeredAt: sys_seconds | Registration::registeredAt_ | ✓ |
| Registration +cancel(now, eventStart): void | Registration::cancel(), BR-03 | ✓ |
| Registration +checkIn(): void | Registration::checkIn() | ✓ |
| Club "1" end of the composition | the Club that owns events_ | ✓ |
| Event "0..*" end of the composition | Club::events_ (std::vector<Event>) | ✓ |
| Event "1" end of "has" | Registration::eventId_ | ✓ |
| Registration "0..*" end of "has" | not a member: RegistrationRepository | ✓ |
| Student "1" end of "makes" | Registration::studentId_ | ✓ |
| Registration "0..*" end of "makes" | not a member: RegistrationRepository | ✓ |
| ClubStatus::Pending | enum class ClubStatus, club.hpp | ✓ |
| ClubStatus::Approved | enum class ClubStatus, club.hpp | ✓ |
| ClubStatus::Rejected | enum class ClubStatus, club.hpp | ✓ |
| RegistrationStatus::Registered | enum class RegistrationStatus, registration.hpp | ✓ |
| RegistrationStatus::Cancelled | enum class RegistrationStatus, registration.hpp | ✓ |
| RegistrationStatus::CheckedIn | enum class RegistrationStatus, registration.hpp | ✓ |
| RegistrationStatus::Waitlisted | enum class RegistrationStatus, registration.hpp | ✓ |

## Code to diagram

| In the code | In the diagram | OK |
|---|---|---|
| Event::description_, Event::isInPast() | added to the diagram | ✓ |
| Student::remindByEmail_ and the consent functions | added to the diagram | ✓ |
| Constructors and const getters | left out on purpose: they follow from the attributes | ✓ |
| RegistrationError | left out on purpose: an error type, not a domain class | ✓ |
| TimePoint, parseTimePoint, formatTimePoint, maskId | left out on purpose: helpers, not domain classes | ✓ |

## Choices of our team

- Ids are `string`, not `int`, because Event already used string ids.
- The student ID is called `id` in Student and `studentId_` in Registration.
- Event uses `TimePoint` (minutes), which converts to `sys_seconds`.

## Differences from the C++ skeleton of the site

1. The skeleton writes the associations as `std::vector<Registration*>` in
   Event and Student. Our Registration stores `eventId_` and `studentId_`,
   because pointers could become invalid after the CSV files are reloaded.
2. The skeleton leaves out `Student.phone`, because `string [0..1]` is not a
   C++ type. Our code uses `std::optional<std::string> phone_`.