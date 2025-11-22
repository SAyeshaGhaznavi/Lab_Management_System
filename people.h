#pragma once
#pragma once
#include "base_items.h"

class Person : public Item
{
protected:
    string email;

public:
    Person() : Item(), email("None") {}
    Person(uint32_t id, const string& name, const string& email)
        : Item(id, name), email(email) {}

    string getEmail() const { return email; }
};

class Attendant : public Person
{
private:
    uint32_t assignedBuildingId;

public:
    Attendant() : Person(), assignedBuildingId(0) {}
    Attendant(uint32_t id, const string& name, const string& email)
        : Person(id, name, email), assignedBuildingId(0) {}

    uint32_t getAssignedBuildingId() const { return assignedBuildingId; }
    void assignBuilding(uint32_t bId) { assignedBuildingId = bId; }

    void save(ofstream& ofs) const override
    {
        ofs.write(reinterpret_cast<const char*>(&id), sizeof(id));
        saveString(ofs, name);
        saveString(ofs, email);
        ofs.write(reinterpret_cast<const char*>(&assignedBuildingId), sizeof(assignedBuildingId));
    }

    void load(ifstream& ifs) override
    {
        ifs.read(reinterpret_cast<char*>(&id), sizeof(id));
        loadString(ifs, name);
        loadString(ifs, email);
        ifs.read(reinterpret_cast<char*>(&assignedBuildingId), sizeof(assignedBuildingId));
    }
};

class Instructor : public Person
{
public:
    Instructor() : Person() {}
    Instructor(uint32_t id, const string& name, const string& email)
        : Person(id, name, email) {}

    void save(ofstream& ofs) const override
    {
        ofs.write(reinterpret_cast<const char*>(&id), sizeof(id));
        saveString(ofs, name);
        saveString(ofs, email);
    }

    void load(ifstream& ifs) override
    {
        ifs.read(reinterpret_cast<char*>(&id), sizeof(id));
        loadString(ifs, name);
        loadString(ifs, email);
    }
};

class TA : public Person
{
public:
    TA() : Person() {}
    TA(uint32_t id, const string& name, const string& email)
        : Person(id, name, email) {}

    void save(ofstream& ofs) const override
    {
        ofs.write(reinterpret_cast<const char*>(&id), sizeof(id));
        saveString(ofs, name);
        saveString(ofs, email);
    }

    void load(ifstream& ifs) override
    {
        ifs.read(reinterpret_cast<char*>(&id), sizeof(id));
        loadString(ifs, name);
        loadString(ifs, email);
    }
};