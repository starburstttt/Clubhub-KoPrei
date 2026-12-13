# Lab-05 · Requirement Engineering

Version 1.0 · 2026-12-13 · Team KoPrei

## Files

| File | Content |
|------|---------|
| interview-script.md | Script of the 20-minute client interview (goals, five sections, questions) |
| interview-notes.md | Notes of the interview with the client's answers in quotes |
| raw-needs.csv | Raw needs N-xx extracted from the interview notes |
| requirements.md | User requirements and FR/NFR classified from the raw needs |
| conflicts.md | Conflicts C1–C3 with options, decision, rationale and client agreement |
| user-stories.md | User stories US-01 to US-16 with Gherkin scenarios and INVEST checks |
| use-case-register.md | Textual use case UC-02 Register for an event, with Mermaid flowchart |
| srs.md | Software Requirements Specification (ISO/IEC/IEEE 29148), v1.1 |
| srs-review.md | Our review findings on the partner team's SRS |
| backlog.csv | Prioritised backlog: MoSCoW, story points, value, sprint, FR ids, issue |
| traceability.csv | Traceability matrix: one row per FR/NFR of srs.md to stories and future tests |
| README.md | This file: files, inputs reused, Must share, quadrant chart, gaps, change log |
| prototype/ | Challenge: clickable prototype of the registration flow |
| prototype-validation.md | Challenge: think-aloud tasks, observations and findings F1–F3 |
| change-requests/CR-001.md | Challenge: change request for the 24-hour cancellation cutoff |
| change-requests/CR-002.md | Challenge: change request for "FULL · join waiting list" |

## Inputs reused

| Input | File | Version, tag or commit |
|-------|------|------------------------|
| Problem statement and stakeholders | lab01/stakeholders.md | 8c072ca |
| Quality attribute scenarios | lab02/quality-scenarios.md | a21062c |
| Data inventory / privacy cases | lab03/ethics-cases.md | 75d3c09 |
| Process and iteration plan | lab04/fundamental-activities.md | f8b7ca2 |

Commit hashes from `git log -1 --format=%h -- labNN/`.

## Backlog

Points from planning poker (1, 2, 3, 5, 8, 13); no story is above 8. Value 1–5 from the client.

| | Must | Should | Could | Total |
|---|---|---|---|---|
| Story points | 28 | 18 | 2 | 48 |

**Must share: 28 SP / 48 SP = 58 % (limit 60 %)**

First proposal was 31 / 48 = 65 % (US-13 as Must). Renegotiated with the client: **US-13 View attendance as a club leader** moved to Should. The organizer view (US-14) stays Must, because check-in at the door needs it; the club leader can review attendance later.

Sprint plan (about 15 SP per sprint, team of five):

- **Sprint 1 (weeks 9–10), 15 SP:** US-01, US-04, US-05, US-06, US-07, US-08. This is the student registration flow, the highest-value corner of the chart. Clubs are seeded as test data until US-02/US-03 are done.
- **Sprint 2 (weeks 11–12), 13 SP:** US-02, US-03, US-12, US-14. These cover club registration and approval, plus check-in and the attendance list.
- Should and Could stories are planned after the Must stories, if capacity allows.

## Value vs effort (Must and Should stories)

x = points / 5 (largest story), y = value / 5. Points that would sit on top of each other are moved by ±0.04 so the labels stay readable.

```mermaid
quadrantChart
    title Must and Should stories: value vs effort
    x-axis Low effort --> High effort
    y-axis Low value --> High value
    quadrant-1 Plan carefully
    quadrant-2 Do first
    quadrant-3 Fill in later
    quadrant-4 Defer
    US-05 Browse: [0.40, 0.97]
    US-04 Publish: [0.62, 0.97]
    US-06 Register: [0.56, 0.92]
    US-12 Check-in: [0.96, 0.97]
    US-01 Account: [0.56, 0.82]
    US-02 Club: [0.64, 0.78]
    US-03 Approve: [0.60, 0.74]
    US-07 Full event: [0.40, 0.80]
    US-08 Duplicate: [0.38, 0.62]
    US-14 Org attendance: [0.44, 0.56]
    US-09 Waiting list: [0.58, 0.62]
    US-13 Leader attendance: [0.64, 0.56]
    US-10 Cancel: [0.96, 0.60]
    US-11 Late cancel: [0.40, 0.40]
    US-16 Report: [0.96, 0.40]
```

## Traceability gaps

All 14 FRs and 20 NFRs of `srs.md` are in `traceability.csv` (34 rows). Rows marked `gap`:

- **UR-02**: 90 % of 10 first-time students register without help in 60 s. No story; checked by a usability test, not a GoogleTest.
- **UR-04**: satisfaction ≥ 4/5 or SUS ≥ 70. No story; usability test only.
- **RR-01**: 99.5 % monthly availability. No story; verified by analysis.
- **RR-02**: automatic restart after a crash. No story or test yet.
- **SR-05**: lock the account after 5 failed logins. No story yet (test name planned).
- **SR-06**: log failed logins and denied access, notify the administrator. No story yet (test name planned).
- **MO-01**: add an external service provider in ≤ 2 person-days. No story; verified by analysis.

Note: SR-03 is covered by US-06 (scenario "Student attempts to view another student's registration"), so SR-03 was added to the Source of US-06.

## Change log

| Date | Version | What changed | Who |
|------|---------|--------------|-----|
| 2026-12-13 | 1.0 | Backlog with MoSCoW, points and value; US-13 moved Must → Should (Must share 65 % → 58 %); traceability matrix for all FR/NFR; GitHub issues for the 10 Must stories | Team KoPrei |