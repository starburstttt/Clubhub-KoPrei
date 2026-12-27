# Registration life cycle: state table

| State      | seatFreed  | cancel    | checkIn   |
|------------|------------|-----------|-----------|
| Registered | illegal    | Cancelled | CheckedIn |
| Waitlisted | Registered | Cancelled | illegal   |
| Cancelled  | illegal    | illegal   | illegal   |
| CheckedIn  | illegal    | illegal   | illegal   |

`cancel` is allowed only if start - now >= 24 h (BR-03).
