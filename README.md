# Campus Parking Management System (prototype)


Logins: admin / admin123, officer / officer123. Members create an account.
Zones are A to E.

## Refined design (MVC)
Model: models.h, View: main.cpp, Controller: controllers.h



SOLID: one controller per job . VisitorPass adds a rule without changing
Permit . and works wherever a Permit is used . User has only the method
every role needs . Dependency inversion is only partial: controllers receive
the Database, but it is a concrete class.

main.cpp and tests.cpp must be built separately.

## Prototype limits
Data is kept in arrays and lost on exit. Sensors, notifications, reports,
walk-in visitors, plate search, University ID checks and dispute decisions
are not included. std::hash is not a secure password hash.
