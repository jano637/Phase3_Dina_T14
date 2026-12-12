// CONTROLLERS: one class for each job
#pragma once
#include <cctype>
#include <ctime>
#include <string>
#include "models.h"

const int MAX = 100;

// all the data of the program (object structures)
struct Database
{
    User* users[MAX];
    int userCount = 0;

    Vehicle vehicles[MAX];
    int vehicleCount = 0;

    Permit* permits[MAX];
    int permitCount = 0;

    ParkingSession sessions[MAX];
    int sessionCount = 0;

    Violation violations[MAX];
    int violationCount = 0;

    Fine fines[MAX];
    int fineCount = 0;

    ParkingZone zones[5];
    int zoneCount = 5;

    Database()
    {
        string names = "ABCDE";
        for (int i = 0; i < 5; i++)
        {
            zones[i].setName(names.substr(i, 1));
        }
    }

    ~Database()
    {
        for (int i = 0; i < userCount; i++)
        {
            delete users[i];
        }

        for (int i = 0; i < permitCount; i++)
        {
            delete permits[i];
        }
    }
};

inline string currentTime()
{
    time_t t = time(0);
    tm local;
    localtime_s(&local, &t);
    char text[20];
    strftime(text, 20, "%Y-%m-%d %H:%M", &local);
    return text;
}

inline bool validZone(string zone)
{
    return zone == "A" || zone == "B" || zone == "C" || zone == "D" || zone == "E";
}

// "abc 1234" and "ABC1234" are the same plate
inline string cleanPlate(string plate)
{
    string result = "";
    for (int i = 0; i < (int)plate.length(); i++)
    {
        if (plate[i] != ' ')
        {
            result += (char)toupper(plate[i]);
        }
    }
    return result;
}

class AccountController
{
private:
    Database& db;
public:
    AccountController(Database& database) : db(database) {}

    User* find(string id)
    {
        for (int i = 0; i < db.userCount; i++)
        {
            if (db.users[i] != nullptr && db.users[i]->getId() == id)
            {
                return db.users[i];
            }
        }
        return nullptr;
    }

    string add(User* user)
    {
        if (user == nullptr)
        {
            return "Invalid user";
        }

        if (find(user->getId()) != nullptr || db.userCount >= MAX)
        {
            delete user;
            return "Account cannot be created";
        }
        db.users[db.userCount++] = user;
        return "Account created";
    }

    User* login(string id, string password)
    {
        User* user = find(id);
        if (user != nullptr && user->checkPassword(password))
        {
            return user;
        }
        return nullptr;
    }
};

class PermitController
{
private:
    Database& db;
public:
    PermitController(Database& database) : db(database) {}

    Vehicle* findVehicle(string plate)
    {
        for (int i = 0; i < db.vehicleCount; i++)
        {
            if (db.vehicles[i].getPlate() == cleanPlate(plate))
            {
                return &db.vehicles[i];
            }
        }
        return nullptr;
    }

    string registerVehicle(string ownerId, string plate, string make, string color)
    {
        plate = cleanPlate(plate);
        if (plate == "" || make == "" || color == "")
        {
            return "All fields are required";
        }
        AccountController accounts(db);

        if (accounts.find(ownerId) == nullptr)
        {
            return "Owner not found";
        }
        if (findVehicle(plate) != nullptr)
        {
            return "Plate already registered";
        }
        if (db.vehicleCount >= MAX)
        {
            return "List is full";
        }
        db.vehicles[db.vehicleCount++] = Vehicle(plate, make, color, ownerId);
        return "Vehicle saved";
    }

    // also used to renew an expired permit
    string apply(string ownerId, string plate, string zone)
    {
        plate = cleanPlate(plate);
        Vehicle* vehicle = findVehicle(plate);
        if (vehicle == nullptr || vehicle->getOwnerId() != ownerId || !validZone(zone))
        {
            return "Wrong plate or zone";
        }
        for (int i = 0; i < db.permitCount; i++)
        {
            Permit* p = db.permits[i];
            if (p == nullptr)
                continue;
            p->updateStatus(currentTime());
            if (p->getPlate() == plate && (p->getStatus() == "Pending" || p->getStatus() == "Active"))
            {
                return "This vehicle already has a permit";
            }
        }
        if (db.permitCount >= MAX)
        {
            return "List is full";
        }
        db.permits[db.permitCount++] = new Permit(plate, ownerId, zone);
        return "Application sent";
    }

    string review(int index, bool approve, string expiry)
    {
        if (index < 0 || index >= db.permitCount || db.permits[index] == nullptr || db.permits[index]->getStatus() != "Pending")
        {
            return "No pending application";
        }
        Permit* p = db.permits[index];
        if (!approve)
        {
            p->reject();
            return "Rejected";
        }
        if (expiry.length() != 10)
        {
            return "Expiry must be YYYY-MM-DD";
        }
        p->approve(expiry);
        return "Approved";
    }

    string addVisitor(string hostId, string plate, string zone, string date, string from, string to)
    {
        plate = cleanPlate(plate);

        AccountController accounts(db);

        if (accounts.find(hostId) == nullptr)
        {
            return "Host not found";
        }
        string start = date + " " + from;
        string end = date + " " + to;
        if (plate == "" || !validZone(zone) || date.length() != 10 || from.length() != 5 ||
                to.length() != 5 || end <= start || end < currentTime() ||db.permitCount >= MAX)
        {
            return "Invalid visit details";
        }
        VisitorPass* p = new VisitorPass(cleanPlate(plate), hostId, zone, start, end);
        p->approve(date);
        db.permits[db.permitCount++] = p;
        return "Visitor QR: " + p->getToken();
    }
};


class GateController
{
private:
    Database& db;
public:
    GateController(Database& database) : db(database) {}

    Permit* findByToken(string token)
    {
        for (int i = 0; i < db.permitCount; i++)
        {
            if (db.permits[i] != nullptr && token != "" && db.permits[i]->getToken() == token)
            {
                return db.permits[i];
            }
        }
        return nullptr;
    }

    ParkingSession* activeSession(string plate)
    {
        for (int i = 0; i < db.sessionCount; i++)
        {
            if (db.sessions[i].getPlate() == plate && db.sessions[i].isActive())
            {
                return &db.sessions[i];
            }
        }
        return nullptr;
    }

    ParkingZone* findZone(string name)
    {
        for (int i = 0; i < db.zoneCount; i++)
        {
            if (db.zones[i].getName() == name)
            {
                return &db.zones[i];
            }
        }
        return nullptr;
    }

    // scanning only checks the permit, it changes nothing
    string scan(string token, string zone)
    {
        Permit* p = findByToken(token);
        if (p == nullptr)
        {
            return "QR not recognized";
        }
        return p->check(zone, currentTime());      // polymorphism
    }

    bool isInside(string token)
    {
        Permit* p = findByToken(token);
        return p != nullptr && activeSession(p->getPlate()) != nullptr;
    }

    string confirmEntry(string token, string zone)
    {
        string result = scan(token, zone);

        if (result != "Approved")
        {
            return result;
        }

        ParkingZone* parkingZone = findZone(zone);

        if (parkingZone == nullptr)
        {
            return "Invalid parking zone";
        }

        Permit* p = findByToken(token);

        if (p == nullptr || isInside(token) ||
                parkingZone->getFreeSpaces() <= 0 ||
                db.sessionCount >= MAX)
        {
            return "Entry not possible";
        }

        db.sessions[db.sessionCount++] =
            ParkingSession(p->getPlate(), zone, currentTime());

        parkingZone->vehicleEntered();

        return "Entry saved";
    }

    string confirmExit(string token)
    {
        Permit* p = findByToken(token);

        if (p == nullptr || !isInside(token))
        {
            return "No active session";
        }

        ParkingSession* session = activeSession(p->getPlate());

        if (session == nullptr)
        {
            return "No active session";
        }

        ParkingZone* zone = findZone(session->getZone());

        if (zone == nullptr)
        {
            return "Parking zone not found";
        }

        session->close(currentTime());
        zone->vehicleLeft();

        return "Exit saved";
    }
};

class FineController
{
private:
    Database& db;
public:
    FineController(Database& database) : db(database) {}

    string report(string plate, string description)
    {
        plate = cleanPlate(plate);
        PermitController permits(db);
        if (permits.findVehicle(plate) == nullptr || description == "" || db.violationCount >= MAX)
        {
            return "Registered plate and description are required";
        }
        db.violations[db.violationCount++] = Violation(plate, description);
        return "Report saved";
    }

    string review(int index, bool approve, int amount)
    {
        if (index < 0 || index >= db.violationCount || db.violations[index].getStatus() != "Pending Review")
        {
            return "No pending report";
        }
        if (!approve)
        {
            db.violations[index].reject();
            return "Rejected";
        }
        PermitController permits(db);

        Vehicle* vehicle =
            permits.findVehicle(db.violations[index].getPlate());

        if (vehicle == nullptr)
        {
            return "Vehicle not found";
        }

        string owner = vehicle->getOwnerId();

        if (amount <= 0 || db.fineCount >= MAX)
        {
            return "Fine not possible";
        }
        db.violations[index].approve();
        db.fines[db.fineCount++] = Fine(owner, amount);
        return "Fine issued";
    }

    string pay(int index)
    {
        if (index < 0 || index >= db.fineCount || !db.fines[index].changeFromUnpaid("Paid"))
        {
            return "Not possible";
        }
        return "Paid";
    }

    string dispute(int index, string ownerId)
    {
        if (index < 0 || index >= db.fineCount || db.fines[index].getOwnerId() != ownerId
                || !db.fines[index].changeFromUnpaid("Disputed"))
        {
            return "Not possible";
        }
        return "Disputed";
    }
};
