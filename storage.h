#pragma once
#include "base_items.h"
#include "venue.h"
#include "people.h"
#include "timings.h"
#include <map>
#include <algorithm>

using namespace std;

//to handle collections, and storage
class DataStore
{
private:
    map<uint32_t, Building> buildings;
    map<uint32_t, Room> rooms;
    map<uint32_t, Attendant> attendants;
    map<uint32_t, Instructor> instructors;
    map<uint32_t, TA> tas;
    map<uint32_t, LabSection> labSections;

    uint32_t nextBuildingId = 1;
    uint32_t nextRoomId = 1;
    uint32_t nextAttendantId = 1;
    uint32_t nextInstructorId = 1;
    uint32_t nextTAId = 1;
    uint32_t nextLabId = 1;

    template<typename T>
    bool exists(uint32_t id, const map<uint32_t, T>& map) const
    {
        return map.count(id) > 0;
    }

    template<typename T>
    const T* get(uint32_t id, const map<uint32_t, T>& map) const
    {
        auto it = map.find(id);
        return (it != map.end()) ? &(it->second) : nullptr;
    }

    template<typename T>
    void saveMap(ofstream& ofs, const map<uint32_t, T>& dataMap) const
    {
        size_t count = dataMap.size();
        ofs.write(reinterpret_cast<const char*>(&count), sizeof(count));
        for (const auto& pair : dataMap)
            pair.second.save(ofs);
    }

    template<typename T>
    void loadMap(ifstream& ifs, map<uint32_t, T>& dataMap)
    {
        dataMap.clear();
        size_t count = 0;
        ifs.read(reinterpret_cast<char*>(&count), sizeof(count));
        for (size_t i = 0; i < count; ++i)
        {
            T obj;
            obj.load(ifs);
            dataMap[obj.getId()] = obj;
        }
    }

    string dayToString(int day) const
    {
        switch (day)
        {
        case 1: return "Monday";
        case 2: return "Tuesday";
        case 3: return "Wednesday";
        case 4: return "Thursday";
        case 5: return "Friday";
        case 6: return "Saturday";
        case 7: return "Sunday";
        default: return "None";
        }
    }

    string timeIntToString(int t) const //for conversion with format
    {
        int hour = t / 100;
        int minute = t % 100;
        string h = (hour < 10 ? "0" : "") + to_string(hour);
        string m = (minute < 10 ? "0" : "") + to_string(minute);
        return h + ":" + m;
    }

public:
    DataStore();
    ~DataStore() = default;

    void saveData(const string& filename = "labs.bin");
    void loadData(const string& filename = "labs.bin");

    uint32_t create_building(const string& name);
    uint32_t create_room(uint32_t buildingId, const string& name, uint32_t capacity);
    uint32_t create_attendant(const string& name, const string& email);
    uint32_t create_instructor(const string& name, const string& email);
    uint32_t create_ta(const string& name, const string& email);
    uint32_t create_lab_section(const string& code, const string& sectionName, uint32_t instructorId);

    bool assign_attendant_to_building(uint32_t buildingId, uint32_t attendantId);
    bool add_ta_to_lab(uint32_t labId, uint32_t taId);
    bool add_schedule_entry(uint32_t labId, uint32_t roomId, int day, int start, int end);

    bool add_timesheet_entry(uint32_t labId, int weekNum, const string& actualStart, const string& actualEnd, bool isMakeup = false);

    const Building* getBuilding(uint32_t id) const { return get(id, buildings); }
    const Room* getRoom(uint32_t id) const { return get(id, rooms); }
    const LabSection* getLabSection(uint32_t id) const { return get(id, labSections); }
    const Instructor* getInstructor(uint32_t id) const { return get(id, instructors); }
    const Attendant* getAttendant(uint32_t id) const { return get(id, attendants); }

    string generateWeeklySchedule() const;
    string generateFilledTimesheetForWeek(int weekNum) const;
    string generateTimesheetForLabInSemester(uint32_t labId) const;

    void loadSampleData();
};