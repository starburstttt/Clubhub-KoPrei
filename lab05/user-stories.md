# ITC Club Hub — User Stories

### US-01 · Create a student account

**As a** visitor  
**I want** to create an account using my name, university email, student ID and password  
**so that** I can access the student features of ITC Club Hub.

**Priority:** Must · **Source:** FR-01, SR-01, PV-01 · **Size:** 3

```gherkin
Scenario: Successful account creation
  Given I am a visitor without an existing account
  When I enter my name, university email, student ID and password
  And I submit the registration
  Then my student account is created
  And my password is stored as a salted hash

Scenario: Missing required information
  Given I am on the account registration page
  When I submit the form with missing required information
  Then the account creation is rejected
  And the system displays an error message

Scenario: Account information persists
  Given I have successfully created an account
  When the program is closed and restarted
  Then my account information is still stored
```

### US-02 · Register a club

**As a** club leader  
**I want** to register my club  
**so that** it can publish events once it is approved.

**Priority:** Must · **Source:** FR-02 · **Size:** 3

```gherkin
Scenario: New club is pending
  Given no club named "Robotics Club" exists
  When I register "Robotics Club" with a description
  Then the club status is "Pending"
  And the administrator sees it in the list of clubs to approve

Scenario: Duplicate club name
  Given a club named "Robotics Club" exists
  When I register "Robotics Club"
  Then the registration is rejected
  And the system displays "Club name already used"
```

### US-03 · Approve or reject a club

**As an** administrator  
**I want** to approve or reject submitted clubs  
**so that** only approved clubs can publish events.

**Priority:** Must · **Source:** FR-03, SR-02 · **Size:** 3

```gherkin
Scenario: Approve a submitted club
  Given a club named "Robotics Club" has been submitted
  And its status is "Pending"
  When I approve the club
  Then its status changes to "Approved"

Scenario: Reject a submitted club
  Given a club named "Robotics Club" has been submitted
  And its status is "Pending"
  When I reject the club
  Then its status changes to "Rejected"
  And the club cannot publish events

Scenario: Unauthorized user attempts approval
  Given I am logged in as a student
  When I attempt to approve a submitted club
  Then the system denies the action
  And the club status remains unchanged
```

### US-04 · Publish an event

**As a** club leader  
**I want** to publish an event for my approved club  
**so that** students can discover and register for it.

**Priority:** Must · **Source:** FR-04, SR-02, SR-04 · **Size:** 3

```gherkin
Scenario: Publish a valid event
  Given I am the leader of an approved club
  When I enter an event title, start time, location and capacity
  And the capacity is between 1 and 100
  Then the event is published
  And students can see the event in the event list

Scenario: Invalid event capacity
  Given I am creating an event
  When I enter a capacity below 1 or above 100
  Then the event is rejected
  And the system displays the valid capacity range

Scenario: Unapproved club attempts to publish
  Given my club has not been approved
  When I attempt to publish an event
  Then the system rejects the request
```

### US-05 · Browse published events

**As a** student  
**I want** to browse published events and see the available seats  
**so that** I can decide which event I want to attend.

**Priority:** Must · **Source:** FR-05, UR-01, PR-01 · **Size:** 2

```gherkin
Scenario: View published events
  Given I am logged in as a student
  When I open the event list
  Then the system displays all published events
  And the available seats are shown for each event

Scenario: No published events
  Given no published events exist
  When I open the event list
  Then the system displays a message that no events are available

Scenario: Event list performance
  Given the system contains 1000 events and 10000 registrations
  When I execute normal system commands
  Then at least 95 percent of commands complete within 2 seconds
```

### US-06 · Register for an event

**As a** student  
**I want** to register for an event that has available seats  
**so that** I can reserve a place to attend it.

**Priority:** Must · **Source:** FR-06, UR-01, UR-03, RR-03, SR-03, CR-001 · **Size:** 3

```gherkin
Scenario: Successful event registration
  Given I am logged in as a student
  And the selected event has available seats
  When I confirm my registration
  Then my registration is saved
  And the available seat count is updated
  And I receive a registration confirmation

Scenario: Display cancellation cutoff
  Given I am viewing an event with available seats
  When I open the event registration details
  Then the system displays the cancellation cutoff deadline
  And the deadline is shown before I confirm registration

Scenario: Registration data persists
  Given my event registration has been confirmed
  When the program is closed or terminated unexpectedly
  And the program is restarted
  Then my confirmed registration is still stored

Scenario: Student attempts to view another student's registration
  Given I am logged in as a student
  When I attempt to access another student's registration data
  Then the system denies access
  And no other student's registration records are exposed
```

### US-07 · Reject registration for a full event

**As a** student  
**I want** the system to reject registration when an event has no seats left  
**so that** the event does not exceed its capacity.

**Priority:** Must · **Source:** FR-07, RR-04 · **Size:** 2

```gherkin
Scenario: Event has no available seats
  Given an event has zero seats left
  When I attempt to register for that event
  Then the registration is rejected
  And the system displays that the event is full
  And the stored registration data remains unchanged

Scenario: Last seat is taken
  Given an event has exactly 1 seat left
  When I register for that event
  Then my registration is saved
  And the event shows 0 seats left
```

### US-08 · Prevent duplicate registration

**As a** student  
**I want** the system to prevent me from registering for the same event twice  
**so that** duplicate registrations do not occur.

**Priority:** Must · **Source:** FR-08, RR-04 · **Size:** 2

```gherkin
Scenario: Duplicate registration
  Given I am already registered for "Robotics Workshop"
  When I attempt to register for "Robotics Workshop" again
  Then the system rejects the registration
  And the system displays "You are already registered"
  And my existing registration remains unchanged

Scenario: Same student registers for a different event
  Given I am registered for "Robotics Workshop"
  When I register for "Coding Night"
  Then my registration for "Coding Night" is saved
```

### US-09 · Join a waiting list

**As a** student  
**I want** to join the waiting list for a full event  
**so that** I can receive a place if another student cancels.

**Priority:** Should · **Source:** FR-09 · **Size:** 3

```gherkin
Scenario: Join waiting list
  Given an event has zero seats left
  And a waiting list is available
  When I request to join the waiting list
  Then the system adds me to the waiting list
  And my waiting-list position is recorded

Scenario: Event is not full
  Given an event has available seats
  When I request to join its waiting list
  Then the system directs me to normal event registration
```

### US-10 · Cancel a registration before the cutoff

**As a** student  
**I want** to cancel my event registration at least 24 hours before the event starts  
**so that** another student on the waiting list can receive the available place.

**Priority:** Should · **Source:** FR-10, UR-03, CR-001 · **Size:** 5

```gherkin
Scenario: Successful cancellation
  Given I am registered for an event
  And the event starts at least 24 hours from now
  When I request to cancel my registration
  Then my registration is cancelled
  And the available seat count is updated

Scenario: Promote the first waiting-list student
  Given I successfully cancel my registration
  And students are waiting for a place
  When the cancellation is processed
  Then the first student on the waiting list is promoted to registered
  And the waiting-list order is maintained
```

### US-11 · Reject cancellation inside the 24-hour cutoff

**As a** student  
**I want** the system to reject cancellation attempts inside the 24-hour cutoff  
**so that** event attendance arrangements remain predictable.

**Priority:** Should · **Source:** FR-10, UR-03, CR-001 · **Size:** 2

```gherkin
Scenario: Cancellation inside 24 hours
  Given I am registered for an event
  And the event starts in less than 24 hours
  When I request to cancel my registration
  Then the cancellation is rejected
  And the system explains the 24-hour cutoff rule
  And my registration remains unchanged

Scenario: Cancellation exactly 24 hours before the event
  Given I am registered for an event
  And the event starts exactly 24 hours from now
  When I request to cancel my registration
  Then the cancellation is accepted
```

### US-12 · Check in a registered student

**As an** organizer  
**I want** to check in a registered student using their student ID  
**so that** the system records their attendance accurately.

**Priority:** Must · **Source:** FR-11, SR-02, SR-04, PR-02, PR-03, RR-03 · **Size:** 5

```gherkin
Scenario: Successful student check-in
  Given I am an authorized organizer
  And the student is registered for the event
  When I enter the student's student ID
  Then the system records the student's check-in
  And the check-in timestamp is saved

Scenario: Student is not registered
  Given I am an authorized organizer
  And the student is not registered for the event
  When I enter the student's student ID
  Then the check-in is rejected
  And no attendance record is created

Scenario: Check-in performance
  Given I am checking in registered students
  When the system processes check-in requests
  Then at least 95 percent of check-ins are confirmed within 3 seconds
  And one organizer can process at least 20 check-ins per minute

Scenario: Unauthorized check-in
  Given I am not authorized for the event
  When I attempt to check in a student
  Then the system denies the action
```

### US-13 · View attendance as a club leader

**As a** club leader  
**I want** to view the registered students and their check-in status for my club's events  
**so that** I can monitor event attendance.

**Priority:** Should · **Source:** FR-12, SR-04, PV-02 · **Size:** 3

```gherkin
Scenario: View club event attendance
  Given I am the leader of the club that owns the event
  When I open the event attendance list
  Then the system displays the registered students
  And their check-in status is displayed

Scenario: Unauthorized attendance access
  Given I am not the leader of the club that owns the event
  When I attempt to view its registration data
  Then the system denies access
  And student information is not displayed
```

### US-14 · View attendance as an organizer

**As an** organizer  
**I want** to view the registered students and their check-in status for events I organize  
**so that** I can manage event attendance.

**Priority:** Must · **Source:** FR-12, SR-04, PV-02 · **Size:** 2

```gherkin
Scenario: View authorized event attendance
  Given I am an authorized organizer for the event
  When I open the event attendance list
  Then the system displays the registered students
  And their check-in status is displayed

Scenario: Unauthorized organizer access
  Given I am not an authorized organizer for the event
  When I attempt to view its registration data
  Then the system denies access
  And student information is not displayed
```

### US-15 · Export event attendance as CSV

**As an** authorized club leader or organizer  
**I want** to export an event's attendance records as a CSV file  
**so that** I can review attendance information outside the system.

**Priority:** Could · **Source:** FR-13 · **Size:** 2

```gherkin
Scenario: Export attendance records
  Given I am authorized to access the event attendance records
  When I request an attendance export
  Then the system generates a CSV file
  And the file contains the event attendance records

Scenario: Unauthorized export
  Given I am not authorized to access the event attendance records
  When I request an attendance export
  Then the system denies the request
```

### US-16 · Generate a monthly administrator report

**As an** administrator  
**I want** to generate a monthly report showing the number of events and registrations per club  
**so that** I can monitor club activity.

**Priority:** Should · **Source:** FR-14, SR-02 · **Size:** 5

```gherkin
Scenario: Generate monthly report
  Given I am logged in as an administrator
  And event and registration records exist
  When I request a report for a selected month
  Then the system displays the number of events per club
  And the system displays the number of registrations per club

Scenario: Count cancelled registrations
  Given a student cancelled an event registration
  When the monthly report is generated
  Then the cancelled registration is counted as not attended

Scenario: Unauthorized report access
  Given I am not logged in as an administrator
  When I attempt to generate a monthly report
  Then the system denies the request
```

---

# INVEST Evaluation

## INVEST Check 1 — US-01 Create a student account

| INVEST | Evaluation |
|---|---|
| Independent | Yes — account creation is a separate function. |
| Negotiable | Yes — the team can discuss the implementation details. |
| Valuable | Yes — students need accounts to access the system. |
| Estimable | Yes — the required account information is specified. |
| Small | Yes — it focuses on one main function. |
| Testable | Yes — successful and unsuccessful account creation can be tested. |

**Result:** US-01 satisfies all six INVEST principles.

## INVEST Check 2 — US-06 Register for an event

| INVEST | Evaluation |
|---|---|
| Independent | Partially — it depends on student accounts and published events. |
| Negotiable | Yes — the team can discuss the registration interface. |
| Valuable | Yes — students can reserve places at events. |
| Estimable | Yes — the registration process and seat updates are defined. |
| Small | Yes — it focuses on registering for one event. |
| Testable | Yes — registration, cutoff display and data persistence can be tested. |

**Result:** US-06 mostly satisfies INVEST. It has dependencies on account creation and event publishing.

## INVEST Check 3 — US-12 Check in a registered student

| INVEST | Evaluation |
|---|---|
| Independent | Partially — it depends on event registration and organizer authorization. |
| Negotiable | Yes — the team can discuss the check-in command and confirmation. |
| Valuable | Yes — organizers need accurate attendance records. |
| Estimable | Yes — student ID input and timestamp recording are specified. |
| Small | Partially — check-in and performance requirements make the story relatively large. |
| Testable | Yes — successful, unsuccessful and performance scenarios can be tested. |

**Result:** US-12 mostly satisfies INVEST. The performance requirements can be tracked as separate technical tasks if needed.

---

# Requirement Traceability

| Requirement | User Story |
|---|---|
| FR-01 | US-01 |
| FR-02 | US-02 |
| FR-03 | US-03 |
| FR-04 | US-04 |
| FR-05 | US-05 |
| FR-06 | US-05, US-06 |
| FR-07 | US-07, US-09 |
| FR-08 | US-08 |
| FR-09 | US-09 |
| FR-10 | US-10, US-11 |
| FR-11 | US-12 |
| FR-12 | US-13, US-14 |
| FR-13 | US-15 |
| FR-14 | US-16 |

## Change Request Traceability

| Change Request | User Stories | Description |
|---|---|---|
| CR-001 | US-06, US-10, US-11 | Display and enforce the 24-hour cancellation cutoff. |
| CR-002 | US-05, US-09 | Display "FULL · join waiting list" for full events when a waiting list is available. |

## Definition of Done

A user story is complete when:

1. Its acceptance criteria have been implemented.
2. The relevant tests pass.
3. The implementation follows the SRS requirements.
4. Another developer has reviewed the implementation.
5. The Product Owner has reviewed the stories and acceptance criteria in the pull request.
6. The backlog and traceability records have been updated where necessary.
