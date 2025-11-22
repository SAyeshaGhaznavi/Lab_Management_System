#pragma once
#include "base_items.h"

using namespace std;

class Building : public Item
{
public:
    Building() : Item() {}
    Building(uint32_t id, const string& name) : Item(id, name) {}

    void save(ofstream& ofs) const override
    {
        ofs.write(reinterpret_cast<const char*>(&id), sizeof(id));
        saveString(ofs, name);
    }

    void load(ifstream& ifs) override
    {
        ifs.read(reinterpret_cast<char*>(&id), sizeof(id));
        loadString(ifs, name);
    }
};

class Room : public Item
{
private:
    uint32_t buildingId;
    uint32_t capacity;

public:
    Room() : Item(), buildingId(0), capacity(0) {}
    Room(uint32_t id, uint32_t bId, const string& name, uint32_t cap)
        : Item(id, name), buildingId(bId), capacity(cap) {}

    uint32_t getBuildingId() const { return buildingId; }
    uint32_t getCapacity() const { return capacity; }

    void save(ofstream& ofs) const override
    {
        ofs.write(reinterpret_cast<const char*>(&id), sizeof(id));
        saveString(ofs, name);
        ofs.write(reinterpret_cast<const char*>(&buildingId), sizeof(buildingId));
        ofs.write(reinterpret_cast<const char*>(&capacity), sizeof(capacity));
    }

    void load(ifstream& ifs) override
    {
        ifs.read(reinterpret_cast<char*>(&id), sizeof(id));
        loadString(ifs, name);
        ifs.read(reinterpret_cast<char*>(&buildingId), sizeof(buildingId));
        ifs.read(reinterpret_cast<char*>(&capacity), sizeof(capacity));
    }
};
