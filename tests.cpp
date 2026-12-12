// Automated tests from Section 10
#include <iostream>
#include "controllers.h"

int failures = 0;

void expect(bool ok, string name)
{
    cout << (ok ? "PASS " : "FAIL ") << name << endl;
    if (!ok)
    {
        failures++;
    }
}

int main()
{
    Database db;
    AccountController accounts(db);
    PermitController permits(db);
    GateController gate(db);
    FineController fines(db);

    accounts.add(new UniversityMember("1001", "pass123"));
    accounts.add(new UniversityMember("1002", "pass123"));

    // AT-03: duplicate plate
    permits.registerVehicle("1001", "ABC1234", "Toyota", "White");
    string dup = permits.registerVehicle("1002", "ABC1234", "Kia", "Red");
    expect(dup == "Plate already registered", "AT-03 duplicate plate rejected");

    // AT-07: approve a permit
    permits.apply("1001", "ABC1234", "A");
    string approved = permits.review(0, true, "2099-12-31");
    expect(approved == "Approved", "AT-07 permit approved");

    // AT-40, AT-41, AT-45: scan, entry, duplicate entry
    string token = db.permits[0]->getToken();
    string scanResult = gate.scan(token, "A");
    expect(scanResult == "Approved", "AT-40 scan approved");
    expect(db.sessionCount == 0, "AT-40 scan alone creates no session");
    string entry = gate.confirmEntry(token, "A");
    expect(entry == "Entry saved", "AT-41 entry saved");
    string secondEntry = gate.confirmEntry(token, "A");
    expect(secondEntry == "Entry not possible", "AT-45 second entry rejected");

    // AT-33: fine only after approval
    fines.report("ABC1234", "Wrong zone");
    expect(db.fineCount == 0, "AT-33 no fine before approval");
    fines.review(0, true, 100);
    expect(db.fineCount == 1, "AT-33 fine issued after approval");
    expect(db.fines[0].getStatus() == "Unpaid", "AT-33 fine is Unpaid");

    if (failures == 0)
    {
        cout << "All tests passed" << endl;
    }
    else
    {
        cout << failures << " test(s) failed" << endl;
    }
    return failures;
}
