# Lab-06 · UML models (v1.0, 2026-12-27)

The diagrams are drawn on gicitc.com (version "Lab-06 v1.0" of each);
their files are in [docs/diagrams](../docs/diagrams/README.md).

| Diagram or file | Content | Led by |
|-----------------|---------|--------|
| Club Hub use cases | actors and goals, 1 include, 1 extend | Sophal |
| use-case-notes.md | the two relationships, use case to story | Roitanak |
| Club Hub domain classes | 4 classes, 2 enumerations, associations, 1 composition | Chhavorn |
| event.hpp, club.hpp, student.hpp, registration.hpp | C++ headers from the class diagram | Sethaleap |
| club.cpp, registration.cpp | business rules in the domain classes | Sethaleap |
| consistency.md | class diagram and code compared in both directions | Sethaleap |
| Register for an event | sequence diagram with alt for the three outcomes | Roitanak |
| Check-in at the door | activity diagram with swimlanes, decisions, fork/join | Roitanak |
| registration_service.hpp, event_repository.hpp, registration_repository.hpp | declarations for the sequence diagram messages | Roitanak |
| Registration life cycle | state machine of a Registration | Hengly |
| state-table.md | next state for each state and event | Hengly |
| registration_rules.hpp, registration_rules.cpp | allowed transitions; illegal ones throw | Hengly |
| registration_rules_test.cpp | 4 legal, 3 illegal and 1 24-hour guard test | Hengly |
| Monthly report | challenge: sequence diagram with loop and opt | Roitanak |
| Monthly report classes | challenge: report classes and the two repository interfaces | Roitanak |
| Club Hub components | challenge: CLI, core, storage, interfaces and CSV files | Roitanak |
| challenge/notes.md | what the next course adds and what stays unchanged | Roitanak |

## Inputs reused
| Input | Version / commit |
|-------|------------------|
| lab05/user-stories.md | bc3f383 |
| lab05/use-case-register.md | bc3f383 |
| lab05/srs.md | bc3f383 |
| lab05/traceability.csv | bc3f383 |

## Change log
| Date | Change | Reason |
|------|--------|--------|
| 2026-12-27 | Lab-06 models and headers created | Lab-06 |
