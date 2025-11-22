#pragma once
#include "base_items.h"
#include <string>

using namespace std;

class ScheduleEntry
{
public:
    uint32_t roomId;
    int dayOfWeek; // here one means monday, going to sunday as 7
    int startTime; // will use 900 for 9 am
    int endTime;

    ScheduleEntry() : roomId(0), dayOfWeek(0), startTime(0), endTime(0) {}
    ScheduleEntry(uint32_t rId, int day, int start, int end)
        : roomId(rId), dayOfWeek(day), startTime(start), endTime(end) {}

    void save(ofstream& ofs) const
    {
        ofs.write(reinterpret_cast<const char*>(&roomId), sizeof(roomId));
        ofs.write(reinterpret_cast<const char*>(&dayOfWeek), sizeof(dayOfWeek));
        ofs.write(reinterpret_cast<const char*>(&startTime), sizeof(startTime));
        ofs.write(reinterpret_cast<const char*>(&endTime), sizeof(endTime));
    }

    void load(ifstream& ifs)
    {
        ifs.read(reinterpret_cast<char*>(&roomId), sizeof(roomId));
        ifs.read(reinterpret_cast<char*>(&dayOfWeek), sizeof(dayOfWeek));
        ifs.read(reinterpret_cast<char*>(&startTime), sizeof(startTime));
        ifs.read(reinterpret_cast<char*>(&endTime), sizeof(endTime));
    }
};

class TimeSheetEntry
{
public:
    int weekNumber;
    string actualStart; 
    string actualEnd;
    bool isMakeup;

    TimeSheetEntry() : weekNumber(0), actualStart("None"), actualEnd("None"), isMakeup(false) {}
    TimeSheetEntry(int week, const string& start, const string& end, bool makeup = false)
        : weekNumber(week), actualStart(start), actualEnd(end), isMakeup(makeup){}

    void save(ofstream& ofs, const Item* entity) const
    {
        ofs.write(reinterpret_cast<const char*>(&weekNumber), sizeof(weekNumber));
        entity->saveString(ofs, actualStart);
        entity->saveString(ofs, actualEnd);
        ofs.write(reinterpret_cast<const char*>(&isMakeup), sizeof(isMakeup));
    }

    void load(ifstream& ifs, Item* entity)
    {
        ifs.read(reinterpret_cast<char*>(&weekNumber), sizeof(weekNumber));
        entity->loadString(ifs, actualStart);
        entity->loadString(ifs, actualEnd);
        ifs.read(reinterpret_cast<char*>(&isMakeup), sizeof(isMakeup));
    }
};

class LabSection : public Item
{
private:
    string courseCode;
    uint32_t instructorId;
    vector<uint32_t> taIds;
    vector<ScheduleEntry> schedules;
    vector<TimeSheetEntry> timeSheets;

public:
    LabSection() : Item(), courseCode("None"), instructorId(0) {}
    LabSection(uint32_t id, const string& code, const string& sectionName, uint32_t insId)
        : Item(id, sectionName), courseCode(code), instructorId(insId) {}

    string getCourseCode() const { return courseCode; }
    uint32_t getInstructorId() const { return instructorId; }
    const vector<uint32_t>& getTAIds() const { return taIds; }
    const vector<ScheduleEntry>& getSchedules() const { return schedules; }
    const vector<TimeSheetEntry>& getTimeSheets() const { return timeSheets; }

    void addTA(uint32_t taId) { taIds.push_back(taId); }
    void addSchedule(const ScheduleEntry& entry) { schedules.push_back(entry); }
    void addTimeSheetEntry(const TimeSheetEntry& entry) { timeSheets.push_back(entry); }

    void save(ofstream& ofs) const override
    {
        ofs.write(reinterpret_cast<const char*>(&id), sizeof(id));
        saveString(ofs, name);
        saveString(ofs, courseCode);
        ofs.write(reinterpret_cast<const char*>(&instructorId), sizeof(instructorId));

        size_t taCount = taIds.size();
        ofs.write(reinterpret_cast<const char*>(&taCount), sizeof(taCount));
        ofs.write(reinterpret_cast<const char*>(taIds.data()), taCount * sizeof(uint32_t));

        size_t scheduleCount = schedules.size();
        ofs.write(reinterpret_cast<const char*>(&scheduleCount), sizeof(scheduleCount));
        for (const auto& sch : schedules) { sch.save(ofs); }

        size_t tsCount = timeSheets.size();
        ofs.write(reinterpret_cast<const char*>(&tsCount), sizeof(tsCount));
        for (const auto& ts : timeSheets) { ts.save(ofs, this); }
    }

    void load(ifstream& ifs) override
    {
        ifs.read(reinterpret_cast<char*>(&id), sizeof(id));
        loadString(ifs, name);
        loadString(ifs, courseCode);
        ifs.read(reinterpret_cast<char*>(&instructorId), sizeof(instructorId));

        size_t taCount = 0;
        ifs.read(reinterpret_cast<char*>(&taCount), sizeof(taCount));
        taIds.resize(taCount);
        ifs.read(reinterpret_cast<char*>(taIds.data()), taCount * sizeof(uint32_t));

        size_t scheduleCount = 0;
        ifs.read(reinterpret_cast<char*>(&scheduleCount), sizeof(scheduleCount));
        schedules.resize(scheduleCount);
        for (auto& sch : schedules) { sch.load(ifs); }

        size_t tsCount = 0;
        ifs.read(reinterpret_cast<char*>(&tsCount), sizeof(tsCount));
        timeSheets.resize(tsCount);
        for (auto& ts : timeSheets) { ts.load(ifs, this); }
    }
};