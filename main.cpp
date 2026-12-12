// VIEW: menus
#include <cstdlib>
#include <iostream>
#include "controllers.h"

string ask(string question)
{
    cout << question << ": ";
    string answer;
    if (!getline(cin, answer))
    {
        exit(0);
    }
    return answer;
}

// numbers on screen start at 1, arrays start at 0
int askIndex()
{
    return atoi(ask("Number").c_str()) - 1;
}

void memberMenu(Database& db, string id, PermitController& permits, GateController& gate, FineController& fines)
{
    while (true)
    {
        string option = ask("\n1 Register vehicle  2 Apply/renew permit  3 Visitor pass  4 My records  5 Dispute fine  0 Logout");
        if (option == "0")
        {
            return;
        }

        if (option == "1")
        {
            string plate = ask("Plate");
            string make = ask("Make");
            string color = ask("Color");
            cout << permits.registerVehicle(id, plate, make, color) << endl;
        }
        else if (option == "2")
        {
            string plate = ask("Plate");
            string zone = ask("Zone A-E");
            cout << permits.apply(id, plate, zone) << endl;
        }
        else if (option == "3")
        {
            string plate = ask("Visitor plate");
            string zone = ask("Zone A-E");
            string date = ask("Date YYYY-MM-DD");
            string from = ask("From HH:MM");
            string to = ask("To HH:MM");
            cout << permits.addVisitor(id, plate, zone, date, from, to) << endl;
        }
        else if (option == "4")
        {
            for (int i = 0; i < db.permitCount; i++)
            {
                Permit* p = db.permits[i];
                if (p != nullptr && p->getOwnerId() == id)
                {
                    cout << p->getPlate() << " " << p->getStatus() << " "
                         << p->getExpiry() << " QR " << p->getToken() << endl;
                }
            }
            for (int i = 0; i < db.fineCount; i++)
            {
                if (db.fines[i].getOwnerId() == id)
                {
                    cout << "Fine " << i + 1 << ": " << db.fines[i].getAmount()
                         << " " << db.fines[i].getStatus() << endl;
                }
            }
            string zones = "ABCDE";
            for (int i = 0; i < 5; i++)
            {
                string zone = zones.substr(i, 1);
                ParkingZone* z = gate.findZone(zone);

                if (z != nullptr)
                {
                    cout << "Zone " << zone << " free (estimate): "
                         << z->getFreeSpaces() << endl;
                }
            }
        }
        else if (option == "5")
        {
            bool found = false;
            for (int i = 0; i < db.fineCount; i++)
            {
                if (db.fines[i].getOwnerId() == id)
                {
                    found = true;
                    cout << "Fine " << i + 1 << ": " << db.fines[i].getAmount()
                        << " " << db.fines[i].getStatus() << endl;
                }
            }
            if (!found)
            {
                cout << "You have no fines" << endl;
                continue;
            }
            int index = askIndex();
            cout << fines.dispute(index, id) << endl;
        }
    }
}

void adminMenu(Database& db, PermitController& permits, FineController& fines)
{
    while (true)
    {
        string option = ask("\n1 Review permit  2 Review violation  3 Mark fine paid  0 Logout");
        if (option == "0")
        {
            return;
        }
        if (option == "1")
        {
            for (int i = 0; i < db.permitCount; i++)
            {
                cout << i + 1 << " " << db.permits[i]->getPlate() << " " << db.permits[i]->getStatus() << endl;
            }
            int index = askIndex();
            bool approve = ask("Approve? y/n") == "y";
            string expiry = ask("Expiry YYYY-MM-DD");
            cout << permits.review(index, approve, expiry) << endl;
        }
        else if (option == "2")
        {
            for (int i = 0; i < db.violationCount; i++)
            {
                cout << i + 1 << " " << db.violations[i].getPlate() << " " << db.violations[i].getDescription()
                     << " " << db.violations[i].getStatus() << endl;
            }
            int index = askIndex();
            bool approve = ask("Approve? y/n") == "y";
            int amount = atoi(ask("Fine amount").c_str());
            cout << fines.review(index, approve, amount) << endl;
        }
        else if (option == "3")
        {
            int index = askIndex();
            cout << fines.pay(index) << endl;
        }
    }
}

void officerMenu(GateController& gate, FineController& fines)
{
    while (true)
    {
        string option = ask("\n1 Gate scan (entry/exit)  2 Report violation  0 Logout");
        if (option == "0")
        {
            return;
        }
        if (option == "1")
        {
            string zone = ask("Gate zone A-E");
            string token = ask("Scan QR");
            if (gate.isInside(token))
            {
                if (ask("Vehicle is inside. Confirm exit? y/n") == "y")
                {
                    cout << gate.confirmExit(token) << endl;
                }
            }
            else
            {
                string result = gate.scan(token, zone);
                cout << result << endl;
                if (result == "Approved" && ask("Confirm entry? y/n") == "y")
                {
                    cout << gate.confirmEntry(token, zone) << endl;
                }
            }
        }
        else if (option == "2")
        {
            string plate = ask("Plate");
            string description = ask("Description");
            cout << fines.report(plate, description) << endl;
        }
    }
}

int main()
{
    Database db;
    AccountController accounts(db);
    PermitController permits(db);
    GateController gate(db);
    FineController fines(db);
    accounts.add(new Administrator("admin", "admin123"));
    accounts.add(new SecurityOfficer("officer", "officer123"));

    while (true)
    {
        string choice = ask("\n1 Login  2 New member  0 Exit");
        if (choice == "0")
        {
            break;
        }
        string id = ask("University ID");
        string password = ask("Password");
        if (choice == "2")
        {
            cout << accounts.add(new UniversityMember(id, password)) << endl;
            continue;
        }
        User* user = accounts.login(id, password);
        if (user == nullptr)
        {
            cout << "Wrong ID or password" << endl;
            continue;
        }
        if (user->getRole() == "member")
        {
            memberMenu(db, id, permits, gate, fines);
        }
        else if (user->getRole() == "admin")
        {
            adminMenu(db, permits, fines);
        }
        else
        {
            officerMenu(gate, fines);
        }
    }
    return 0;
}
