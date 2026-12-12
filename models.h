// MODEL: all data is private and changed only through methods
#pragma once
#include <ctime>
#include <functional>
#include <random>
#include <string>
using namespace std;

class User                         // abstract class
{
private:
    string id;
    size_t passwordHash;
public:
    User(string userId, string password) : id(userId), passwordHash(hash<string>()(userId + password)) {}
    virtual ~User() {}
    string getId()
    {
        return id;
    }
    bool checkPassword(string password)
    {
        return hash<string>()(id + password) == passwordHash;
    }
    virtual string getRole() = 0;
};


class UniversityMember : public User
{
public:
    UniversityMember(string id, string password) : User(id, password) {}
    string getRole()
    {
        return "member";
    }
};

class Administrator : public User
{
public:
    Administrator(string id, string password) : User(id, password) {}
    string getRole()
    {
        return "admin";
    }
};

class SecurityOfficer : public User
{
public:
    SecurityOfficer(string id, string password) : User(id, password) {}
    string getRole()
    {
        return "officer";
    }
};

class Vehicle
{
private:
    string plate, make, color, ownerId;
public:
    Vehicle() {}
    Vehicle(string p, string m, string c, string o) : plate(p), make(m), color(c), ownerId(o) {}
    string getPlate()
    {
        return plate;
    }
    string getOwnerId()
    {
        return ownerId;
    }
};

class ParkingZone
{
private:
    string name;
    int capacity = 50, occupied = 0;
public:
    void setName(string n)
    {
        name = n;
    }
    string getName()
    {
        return name;
    }
    int getFreeSpaces()
    {
        if (occupied >= capacity)
        {
            return 0;
        }
        return capacity - occupied;
    }
    void vehicleEntered()
    {
        if (occupied < capacity)
        {
            occupied++;
        }
    }

    void vehicleLeft()
    {
        if (occupied > 0)
        {
            occupied--;
        }
    }
};

class QRCredential
{
private:
    string token;
public:
    void generate()
    {
        random_device random;
        token = to_string( random());
    }
    string getToken()
    {
        return token;
    }
};

class Permit
{
private:
    string plate, ownerId, zone, status = "Pending", expiry;
    QRCredential qr;               // composition
public:
    Permit(string p, string o, string z) : plate(p), ownerId(o), zone(z) {}
    virtual ~Permit() {}
    string getPlate()
    {
        return plate;
    }
    string getOwnerId()
    {
        return ownerId;
    }
    string getZone()
    {
        return zone;
    }
    string getStatus()
    {
        return status;
    }
    string getExpiry()
    {
        return expiry;
    }
    string getToken()
    {
        return qr.getToken();
    }
    void approve(string expiryDate)
    {
        status = "Active";
        expiry = expiryDate;
        qr.generate();
    }
    void reject()
    {
        status = "Rejected";
    }
    void updateStatus(string now)            // now: "YYYY-MM-DD HH:MM"
    {
        if (status == "Active" && now.substr(0, 10) > expiry)
        {
            status = "Expired";
        }
    }
    virtual string check(string atZone, string now)
    {
        updateStatus(now);
        if (status != "Active")
        {
            return "Permit is " + status;
        }
        if (zone != atZone)
        {
            return "Not valid for this zone";
        }
        return "Approved";
    }
};
class VisitorPass : public Permit
{
private:
    string from, to;
public:
    VisitorPass(string p, string host, string z, string f, string t) : Permit(p, host, z), from(f), to(t) {}
    string check(string atZone, string now)
    {
        string result = Permit::check(atZone, now);
        if (result == "Approved" && (now < from || now > to))
        {
            return "Outside the visit time";
        }
        return result;
    }
};

class ParkingSession
{
private:
    string plate, zone, entryTime, exitTime;
public:
    ParkingSession() {}
    ParkingSession(string p, string z, string time) : plate(p), zone(z), entryTime(time) {}
    string getPlate()
    {
        return plate;
    }
    string getZone()
    {
        return zone;
    }
    bool isActive()
    {
        return exitTime == "";
    }
    void close(string time)
    {
        exitTime = time;
    }
};

class Violation
{
private:
    string plate, description, status = "Pending Review";
public:
    Violation() {}
    Violation(string p, string d) : plate(p), description(d) {}
    string getPlate()
    {
        return plate;
    }
    string getDescription()
    {
        return description;
    }
    string getStatus()
    {
        return status;
    }
    void approve()
    {
        status = "Approved";
    }
    void reject()
    {
        status = "Rejected";
    }
};

class Fine
{
private:
    string ownerId, status = "Unpaid";
    int amount = 0;
public:
    Fine() {}
    Fine(string o, int a) : ownerId(o), amount(a) {}
    string getOwnerId()
    {
        return ownerId;
    }
    string getStatus()
    {
        return status;
    }
    int getAmount()
    {
        return amount;
    }
    bool changeFromUnpaid(string newStatus)
    {
        if (status != "Unpaid" || (newStatus != "Paid" && newStatus != "Disputed"))
        {
            return false;
        }
        status = newStatus;
        return true;
    }
};
