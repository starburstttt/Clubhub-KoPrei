# Software Requirements Specification (ISO/IEC/IEEE 29148)

**Project:** ITC Club Hub
**Version:** 1.1  |  **Date:** 2026-12-13
**Authors:** Team KoPrei

---

## 1. Introduction

### 1.1 Purpose
This document specifies the requirements of ITC Club Hub, a system for registering clubs, publishing events, registering students for events and checking them in. It is intended for the development team, the TA (client), the instructor and the other stakeholders listed in REF-1.

### 1.2 Scope
ITC Club Hub is implemented as a C++ core with a command-line interface.

**In scope**
- Registering and approving clubs
- Publishing and managing events
- Student registration and cancellation, including capacity and possibly a waiting list
- Check-in of registered students at an event
- Attendance lists for club leaders and organizers
- A monthly activity report for administrators

**Out of scope**
- Reminders and other notifications to students
- Online payment and ticketing (future work, see MO-01)
- Web or PWA front end, QR scanning and offline check-in on phones (described in REF-2 QAS-02, QAS-03 and QAS-06 and deferred to a later version)
- Native mobile applications

### 1.3 Overview
Section 2 lists the referenced documents. Section 3 gives the external interfaces (3.1), the functional requirements (3.2) and the quality requirements (3.3 to 3.8). Section 4 gives the verification matrix. Section 5 contains the appendices.

### 1.4 Definitions
| Term | Definition |
|---|---|
| Club | An organization of students that owns and hosts events. |
| Student | A person with an account who can browse events and register for them. |
| Club leader | A student who registers a club and publishes its events. |
| Organizer | A student appointed by a club leader to run check-in and view attendance for the club's events. |
| Administrator | A user who approves clubs and oversees activity for the whole system. |
| Event | A scheduled activity hosted by a club, with a title, a start time, a location and a capacity. |
| Capacity | The maximum number of registrations an event accepts. |
| Seats left | Capacity of an event minus its number of registrations. |
| Registration | A student's confirmed place at an event. |
| Waiting list | An ordered queue of students who requested a place after capacity was reached. |
| Check-in | The recording of a registered student's arrival at an event. |
| Attendance record | A stored entry linking a student, an event and a check-in timestamp. |

---

## 2. References
| ID | Document |
|---|---|
| REF-1 | lab01/stakeholders.md |
| REF-2 | lab02/quality-scenarios.md (QAS-01 to QAS-06) |
| REF-3 | lab03/ethics-cases.md (Scenario A, Scenario B) |
| REF-4 | lab04/fundamental-activities.md |
| REF-5 | lab05/prototype-validation.md (F1, F2, F3) |
| REF-6 | lab05/change-requests/CR-001.md; lab05/change-requests/CR-002.md |

---

## 3. Specific Requirements

### 3.1 External Interfaces

#### 3.1.1 User interface
All users (students, club leaders, organizers and administrators) interact with the system through a text-based command-line interface. Each function in Section 3.2 is invoked by a command, and the system writes its result or an error message (see UR-03) to the console.

#### 3.1.2 Software interfaces
The system stores accounts, clubs, events, registrations and attendance records in local files so that they persist between runs (see RR-03). Attendance records can be exported as CSV files (see FR-13).

#### 3.1.3 Hardware interfaces
The system has no direct hardware interfaces. It runs on a standard desktop or laptop computer that can compile and run C++ programs.

#### 3.1.4 Communications interfaces
None in this version. Network access, web front ends and external services are out of scope (see Section 1.2); future service providers are covered by MO-01.

### 3.2 Functions

| ID | Requirement | Priority | Source | Verification |
|---|---|---|---|---|
| FR-01 | The system shall allow a visitor to create an account using a name, a university email, a student ID and a password. | Must | REF-1 Students | Test |
| FR-02 | The system shall allow a club leader to submit a club for registration with a name and a description. | Must | REF-1 Club leaders | Test |
| FR-03 | The system shall allow an administrator to approve or reject a submitted club. | Must | REF-1 Administrators | Test |
| FR-04 | The system shall allow a club leader of an approved club to publish an event with a title, a start time, a location and a capacity of 1 to 100. | Must | REF-1 Club leaders | Test |
| FR-05 | The system shall list all published events to a student, showing the seats left of each event and indicating "FULL · join waiting list" when seats left equal 0 and waiting list is available. | Must | REF-1 Students; REF-4 (US-21 seats left); REF-6 (CR-002) | Test |
| FR-06 | The system shall allow a student to register for an event that has seats left and display the cancellation cutoff deadline (at least 24 hours before event start) prior to registration. | Must | REF-1 Students; REF-6 (CR-001) | Test |
| FR-07 | The system shall reject a registration when the seats left of the event equal 0. | Must | REF-4 Specification (capacity rule) | Test |
| FR-08 | The system shall reject a registration when the student is already registered for the same event. | Must | REF-4 Specification (duplicate rule) | Test |
| FR-09 | The system shall add a student to the waiting list when the student requests a place at a full event. | Should | Team decision; REF-6 (CR-002) | Test |
| FR-10 | The system shall allow a student to cancel a registration at least 24 hours before the event start time and promote the first student on the waiting list to registered when a registration is cancelled; cancellations inside 24 hours of event start shall be rejected. | Should | Team decision; REF-6 (CR-001) | Test |
| FR-11 | The system shall record a check-in with a timestamp when an organizer enters the student ID of a registered student. | Must | REF-1 Organisers | Test |
| FR-12 | The system shall display to the club leader and organizers of an event the list of registered students and their check-in status. | Must | REF-1 Club leaders, Organisers | Demo |
| FR-13 | The system shall export the attendance records of an event as a CSV file. | Could | Team decision | Inspection |
| FR-14 | The system shall generate for an administrator a monthly report with the number of events and registrations per club, counting a cancelled registration as not attended. | Should | REF-1 Administrators; REF-3 Scenario B | Test |

### 3.3 Usability
| ID | Requirement | Priority | Source | Verification |
|---|---|---|---|---|
| UR-01 | The system shall allow a first-time student to go from the event list to a registration confirmation in 4 steps or fewer. | Should | REF-2 QAS-03 | Demo |
| UR-02 | In a usability test with at least 10 first-time students, at least 90% shall complete a registration without help, in 60 seconds or less on average. | Should | REF-2 QAS-03 | Test |
| UR-03 | The system shall display for each rejected input or action (including late cancellation attempts inside the 24-hour cutoff) a message stating the cause and the corrective action, and shall keep the data already entered. | Should | REF-2 QAS-03; REF-6 (CR-001) | Test |
| UR-04 | In the usability test of UR-02, the average satisfaction score shall be at least 4 out of 5, or the SUS score at least 70. | Could | REF-2 QAS-03 | Test |

### 3.4 Performance
| ID | Requirement | Priority | Source | Verification |
|---|---|---|---|---|
| PR-01 | The system shall complete 95% of commands within 2 seconds with 1000 stored events and 10000 stored registrations. | Must | Team decision | Test |
| PR-02 | The system shall confirm a check-in within 3 seconds for at least 95% of check-ins. | Must | REF-2 QAS-02 | Test |
| PR-03 | The system shall process at least 20 check-ins per minute for one organizer. | Must | REF-2 QAS-02 | Test |

### 3.5 Reliability
| ID | Requirement | Priority | Source | Verification |
|---|---|---|---|---|
| RR-01 | The system shall be available at least 99.5% of each month (216 minutes of downtime or less), and at least 99.9% between 18:00 and 21:00 on Fridays, with up to 3000 registered students. | Should | REF-2 QAS-01 | Analysis |
| RR-02 | The system shall restart automatically after a process crash and continue to serve requests. | Should | REF-2 QAS-01 | Test |
| RR-03 | The system shall retain every confirmed registration and check-in record after the program is closed or terminated unexpectedly. | Must | Team decision | Test |
| RR-04 | The system shall reject an invalid command without changing stored data. | Must | Team decision | Test |

### 3.6 Security
| ID | Requirement | Priority | Source | Verification |
|---|---|---|---|---|
| SR-01 | The system shall store passwords only as salted hashes. | Must | REF-2 QAS-04 | Inspection |
| SR-02 | The system shall require login before executing any command except create-account and login. | Must | REF-1 Institute IT staff; REF-2 QAS-04 | Test |
| SR-03 | The system shall deny a user access to the registration data of another student, with 0 records exposed in a security test of unauthorized attempts. | Must | REF-2 QAS-04 | Test |
| SR-04 | The system shall allow only the club leader and organizers of a club to publish, edit or check in attendees for that club's events. | Must | REF-1 Club leaders | Test |
| SR-05 | The system shall lock an account for 15 minutes after 5 failed logins within 10 minutes. | Should | REF-2 QAS-04 | Test |
| SR-06 | The system shall write each failed login and each denied access to a log within 1 minute and notify the administrator within 5 minutes. | Should | REF-2 QAS-04 | Test |

### 3.7 Privacy
| ID | Requirement | Priority | Source | Verification |
|---|---|---|---|---|
| PV-01 | The system shall collect only the name, university email and student ID of a student. | Must | REF-1 Institute IT staff | Inspection |
| PV-02 | The system shall show the names and contact data of registered students only to the club leader and organizers of the club that owns the event. | Must | REF-3 Scenario A | Test |

### 3.8 Modifiability
| ID | Requirement | Priority | Source | Verification |
|---|---|---|---|---|
| MO-01 | The system shall allow a developer to add a new external service provider (for example a payment gateway) through existing interfaces in 2 person-days or fewer, with 0 changes to the core registration code. | Could | REF-2 QAS-05 | Analysis |

---

## 4. Verification

| Req. ID | Test | Inspection | Demo | Analysis |
|---|---|---|---|---|
| FR-01 | X | | | |
| FR-02 | X | | | |
| FR-03 | X | | | |
| FR-04 | X | | | |
| FR-05 | X | | | |
| FR-06 | X | | | |
| FR-07 | X | | | |
| FR-08 | X | | | |
| FR-09 | X | | | |
| FR-10 | X | | | |
| FR-11 | X | | | |
| FR-12 | | | X | |
| FR-13 | | X | | |
| FR-14 | X | | | |
| UR-01 | | | X | |
| UR-02 | X | | | |
| UR-03 | X | | | |
| UR-04 | X | | | |
| PR-01 | X | | | |
| PR-02 | X | | | |
| PR-03 | X | | | |
| RR-01 | | | | X |
| RR-02 | X | | | |
| RR-03 | X | | | |
| RR-04 | X | | | |
| SR-01 | | X | | |
| SR-02 | X | | | |
| SR-03 | X | | | |
| SR-04 | X | | | |
| SR-05 | X | | | |
| SR-06 | X | | | |
| PV-01 | | X | | |
| PV-02 | X | | | |
| MO-01 | | | | X |

---