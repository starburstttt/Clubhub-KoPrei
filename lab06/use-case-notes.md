# Lab-06 Task 1: use case notes

Diagram: "Club Hub use cases" on gicitc.com, version Lab-06 v1.0.

## Relationships
- «include» Register for event → Identify student: a registration always
  belongs to one student, so the system must identify the student every
  time (US-06). "Check in student" (US-12) needs the same step, so it is
  written once as its own use case. We draw only one include, as the lab asks.
- «extend» Join waiting list → Register for event: this is optional and
  happens only when the event is full (US-07). The student may then ask for
  a place on the waiting list (US-09). Registration is complete without it.

## Use case to story
| Use case | Actor(s) | Stories |
|---|---|---|
| Create account | Student | US-01 |
| Browse events | Student | US-05 |
| Register for event | Student, Email Service | US-06, US-07, US-08 |
| Join waiting list | Student (through Register for event) | US-09 |
| Cancel registration | Student | US-10, US-11 |
| Identify student | (included) | US-06, US-12 |
| Check in student | Organiser | US-12 |
| View attendance | Organiser, Club Leader | US-13, US-14 |
| Export attendance | Organiser, Club Leader | US-15 |
| Register club | Club Leader | US-02 |
| Publish event | Club Leader | US-04 |
| Approve club | Administrator | US-03 |
| Generate monthly report | Administrator | US-16 |

All ten Must stories are covered: US-01 to US-08, US-12 and US-14.

## Choices of our team
- "Visitor" (US-01) is merged into Student: a visitor is a student who has
  no account yet.
- "Approve club" also covers rejecting a club (US-03).
- Email Service is a secondary actor: it sends the registration confirmation
  (US-06, and the Lab-02 context diagram). Reminders are left out because the
  SRS puts them out of scope.