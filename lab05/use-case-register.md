# Use Case Register — ITC Club Hub

## UC-01 · Register for an Event

| Field | Description |
|---|---|
| **Use Case ID** | UC-01 |
| **Use Case Name** | Register for an Event |
| **Primary Actor** | Student |
| **Supporting Actors** | ITC Club Hub System |
| **Priority** | Must |
| **Related Requirements** | FR-05, FR-06, FR-07, FR-08, FR-09, UR-01, UR-03, RR-03, SR-02, SR-03 |
| **Trigger** | A student selects an event and requests to register. |

### 1. Description

This use case describes how a student browses published events and registers for an event that has available seats. The system displays the cancellation cutoff deadline before the student confirms registration.

### 2. Preconditions

- The student has created an account and logged in.
- The event has been published by an approved club.
- The event is available in the published event list.

### 3. Main Success Flow

| Step | Actor | Action |
|---|---|---|
| 1 | Student | Opens the published event list. |
| 2 | System | Displays published events and the seats left for each event. |
| 3 | Student | Selects an event. |
| 4 | System | Displays the event details, available seats and cancellation cutoff deadline. |
| 5 | Student | Chooses to register for the event. |
| 6 | System | Checks that the event has available seats. |
| 7 | System | Checks that the student is not already registered for the same event. |
| 8 | System | Confirms the student's registration and updates the available seats. |
| 9 | System | Displays a registration confirmation to the student. |

### 4. Alternative Flows

**A1 · Event is Full**

- At Step 6, the system finds that the event has zero seats left.
- The system rejects the registration.
- If a waiting list is available, the system displays **"FULL · join waiting list"**.
- The student may choose to join the waiting list.
- The system adds the student to the waiting list and confirms the request.
- The use case ends.

**A2 · Student Already Registered**

- At Step 7, the system finds that the student is already registered for the event.
- The system rejects the duplicate registration.
- The system displays a message explaining that the student is already registered.
- The use case ends.

**A3 · Invalid Registration Request**

- At Step 5, the student submits an invalid command or input.
- The system rejects the request.
- The system displays the cause of the error and explains how to correct it.
- Previously entered data is preserved.
- The student may try again.

**A4 · Event Becomes Full Before Confirmation**

- After the student selects the event but before registration is confirmed, another student takes the final available seat.
- The system checks the latest seat availability.
- The system rejects the registration because no seats remain.
- If a waiting list is available, the system offers the student the option to join it.
- The use case ends.

### 5. Postconditions

**Success:**
- The student's registration is stored successfully.
- The event's available seat count is updated.
- The student receives a registration confirmation.
- The registration remains stored after the program closes or terminates unexpectedly.

**Failure:**
- No duplicate or invalid registration is created.
- The event's stored registration data remains unchanged when the request is rejected.

### 6. Business Rules

- A student can register only when seats are available.
- A student cannot register more than once for the same event.
- The system must display the cancellation cutoff deadline before registration.
- The cancellation cutoff must be at least 24 hours before the event starts.
- When an event is full, the system must reject registration.
- If a waiting list is available, the student may request to join it.