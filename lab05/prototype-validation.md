# ClubHub Prototype Validation Plan & Session Results

## Overview
- **Prototype entry point:** `lab05/prototype/index.html` (`pages/dashboard.html`, `pages/my-registrations.html`)
- **Participants:** 2 external students (`U1`, `U2`) outside Team KoPrei
- **Protocol:** Moderated think-aloud testing. No hints or help during tasks; every pause and hesitation is recorded as data.

---

## Think-Aloud Instructions
Read aloud to each participant before Task 1:
> "Say out loud what you are looking for, what you expect before clicking, and anything unclear. There are no wrong answers—we are testing the prototype, not you. Please keep talking through pauses; I will not give hints unless you are completely blocked."

---

## Tasks
1. **Task 1 — Register for an open event:** Sign in, pick an event with seats remaining, inspect its details, and register.
2. **Task 2 — Register for a full event:** Find an event with no seats left, try to register, and see what happens.
3. **Task 3 — Cancel a registration:** Open your registrations and cancel one booking.

---

## Observer Checklist
Record for every task and user:
- **Duration (s)** and **completion status**
- **Exact quotes** and **hesitation points** (where they pause, re-read, or hover)
- **Friction / navigation detours**
- **User suggestions**

---

## Session Logs

### U1 (Sreypich M., External Student)
- **Task 1 (Open event):** **24s** · Completed with hesitation. Hesitated ~7s on the event detail view before clicking Register: *"Until when can I cancel if my schedule changes?"*
- **Task 2 (Full event):** **13s** · Completed. Spotted `FULL` on Hackathon Kickoff and clicked Join Waiting List.
- **Task 3 (Cancel registration):** **70s** · Completed with major navigation friction. Stayed on the event/confirmation screen looking for a Cancel link before noticing **My Registrations** in the top bar: *"Where are my registrations? I don't see a way to cancel from here."*

### U2 (Vannak K., External Student)
- **Task 1 (Open event):** **18s** · Completed with hesitation. Paused ~5s on event details asking: *"Until when can I cancel before registering?"*
- **Task 2 (Full event):** **16s** · Completed with detour. Clicked into a full event expecting open seats because the list card did not immediately highlight full + waitlist status until opening the detail view: *"Oh, I didn't notice the event was full until after clicking."*
- **Task 3 (Cancel registration):** **22s** · Completed. Found **My Registrations**, clicked **Cancel**, and reached the cancellation screen.

---

## Findings

| # | Finding | User | Severity | Affects | Action |
|---|---|---|---|---|---|
| F1 | Both users asked "until when can I cancel?" before registering | U1, U2 | Major | FR-06, FR-10, US-02, US-04 | CR-001: show the cancellation deadline on the event page and enforce cutoff rule |
| F2 | U2 did not notice the event was full until after clicking | U2 | Minor | FR-05, FR-09, US-02, US-09 | CR-002: show "FULL · join waiting list" in the event list |
| F3 | Task "cancel" took 70 s: "my registrations" was hard to find | U1 | Minor | US-04 | No requirement change; design note for Lab-06 |

---

## Design Notes for Lab-06
- **F3 (`US-04`):** Surface **My Registrations** more prominently after registration confirmation (e.g., a clear secondary button right on the confirmation card in addition to the top navigation bar) so students can locate existing bookings and cancellations faster without changing functional requirements.