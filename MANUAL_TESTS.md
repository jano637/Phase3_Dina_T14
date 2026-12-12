# Manual tests (write what happened, then Pass or Fail)

| ID | Steps | Expected | Actual | Pass/Fail |
|---|---|---|---|---|
| AT-01 | Member registers ABC1234 | Vehicle saved | Vehicle saved | Pass |
| AT-03 | Register "abc 1234" again | Plate already registered | Plate already registered | Pass |
| AT-07 | Apply in zone A, admin approves | Active, with expiry and QR | Approved. Record shows ABC1234 Active 2099-12-31 with a QR token | Pass |
| AT-17 | Officer scans the QR at zone B | Not valid for this zone | Not valid for this zone | Pass |
| AT-40 | Scan at zone A, answer n | No entry saved, 50 spaces free | No message after n. Zone A free: 50 | Pass |
| AT-41 | Scan at zone A, answer y | Entry saved, 49 spaces free | Entry saved. Zone A free: 49 | Pass |
| AT-42 | Scan again, answer y | Exit saved, 50 spaces free | Vehicle is inside, Confirm exit y. Exit saved. Zone A free: 50 | Pass |
| AT-33 | Report violation, admin approves | Fine is Unpaid | Report saved. Fine issued. Fine 1: 100 Unpaid | Pass |
| AT-67 | Member disputes the fine | Disputed | Disputed | Pass |
