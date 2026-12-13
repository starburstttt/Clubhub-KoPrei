# Requirements (classified) · ITC Club Hub
Version 0.1 · 2026-10-07 · Team <KoPrei>

## 1. User requirements (UR)

| Id | Requirement (plain language) | Source need ids | Type |
|---|---|---|---|
| UR-01 | A student can see all upcoming club events. | N1 | F |
| UR-02 | A student can register for an event. | N2, N6 | F |
| UR-03 | A student can cancel their registration. | N4 | F |
| UR-04 | A club leader can create and publish an event. | N3 | F |
| UR-05 | An administrator can approve events. | N8 | F |
| UR-06 | An organiser can check students in at the door. | N5 | F |
| UR-07 | The system is fast and easy to use on a phone. | N9 | NF |
| UR-08 | Students' personal data is protected. | N10 | NF |

## 2. Rejected or deferred needs

| Need id | Need | Decision | Reason |
|---|---|---|---|
| N11 | Online payment for tickets | Deferred | Release 1 covers free events only. |
| N12 | Chat between students | Rejected | Not needed for the core goal. |
| N13 | Room booking | Deferred | Needs integration with the campus system. |

## 3. Functional requirements (FR)

| Id | Requirement | Refines | Business rule | Conflict |
|---|---|---|---|---|
| FR-01 | The system shall list all published events sorted by date. | UR-01 | | |
| FR-02 | The system shall allow a student to filter events by club. | UR-01 | | |
| FR-03 | The system shall allow a logged-in student to register for an event that has free places without entering a phone number, unless the event is an off-campus trip. | UR-02 | BR-1 | C1 (changed) |
| FR-04 | The system shall reject a registration when the event is full. | UR-02 | BR-2 | |
| FR-05 | The system shall send the student a confirmation after a successful registration. | UR-02 | | |
| FR-06 | The system shall allow a student to cancel a registration until 24 hours before the event starts. | UR-03 | BR-3 | C2 (changed) |
| FR-07 | The system shall block cancellation of a registration less than 24 hours before the event starts. | UR-03 | BR-3 | C2 (changed) |
| FR-08 | The system shall allow a club leader to create an event with title, date, place, capacity and an on-campus or off-campus trip type. | UR-04 | | C1 (changed) |
| FR-09 | The system shall allow a club leader to submit an event for publication. | UR-04 | BR-4 | C3 (changed) |
| FR-10 | The system shall allow an administrator to approve or reject an event submitted for review. | UR-05 | BR-4 | C3 (changed) |
| FR-11 | The system shall make an event visible to students only after it is published. | UR-05 | BR-4 | C3 (changed) |
| FR-12 | The system shall allow an organiser to mark a registered student as checked in. | UR-06 | BR-5 | |
| FR-13 | The system shall require a phone number at registration for an off-campus trip. | UR-02 | | C1 (new) |
| FR-14 | The system shall publish an event immediately when the club is approved. | UR-04 | | C3 (new) |
| FR-15 | The system shall send an event to the administrator for review before publication when the club is new or flagged. | UR-05 | | C3 (new) |
## 4. Non-functional requirements (NFR)

| Id | ISO/IEC 25010 category | Requirement (with measure) | Refines | Source |
|---|---|---|---|---|
| NFR-01 | Performance efficiency | The system shall complete a check-in within 1.0 s for 95% of requests. | UR-06 | Lab-02 S1 |
| NFR-02 | Reliability | The system shall be available at least 99% of the time during the registration period. | UR-02 | Lab-02 S2 |
| NFR-03 | Interaction capability | A new student shall be able to register for an event in at most 3 minutes without help. | UR-02 | Lab-02 S3 |
| NFR-04 | Security | The system shall store passwords only in hashed form and require login before any registration. | UR-08 | Lab-02 S4 |
| NFR-05 | Compatibility | The system shall display correctly on the latest two versions of Chrome, Safari and Firefox and on screens 360 px wide or more. | UR-07 | Lab-02 S5 |

## 5. Privacy requirements (PR)

| Id | Data field | Requirement | Who may see it | Retention | Refines | Source |
|---|---|---|---|---|---|---|
| PR-01 | Name | The system shall collect the name as mandatory. | Organiser, club leader of the event | 12 months after the event | UR-08 | Lab-03 name |
| PR-02 | Student email | The system shall use the email only for event confirmations. | Organiser | 12 months after last activity | UR-08 | Lab-03 email |
| PR-03 | Phone | The system shall collect the phone number as optional. | Organiser of the event | 30 days after the event | UR-08 | Lab-03 phone |

## 6. Traceability check

| Raw need | Traced to |
|---|---|
| N1 | UR-01 |
| N2, N6 | UR-02 |
| N3 | UR-04 |
| N4 | UR-03 |
| N5 | UR-06 |
| N8 | UR-05 |
| N9 | UR-07 |
| N10 | UR-08 |
| N11, N12, N13 | Rejected/deferred table |

## 7. Business rules coverage

| Business rule (from brief) | Appears as |
|---|---|
| A student must be logged in to register, and can register only once per event. | FR-03 |
| Each event has a maximum capacity, and no registration is accepted when it is full. | FR-04 |
| A student can cancel a registration only until 24 hours before the event starts. | FR-06, FR-07 |
| Events from approved clubs are published directly, while events from new or flagged clubs need administrator review. | FR-09, FR-10, FR-11 |
| A phone number is optional at registration and mandatory for off-campus trips. | FR-12 |