#include "storage.h"
#include <iostream>
#include <iomanip>
#include <sstream>

using namespace std;

DataStore::DataStore()
{
    loadData();
}

void DataStore::saveData(const string& filename)
{
    ofstream ofs(filename, ios::binary);
    if (!ofs.is_open())
    {
        cerr << "Error! File couldnt be opened. Name is: " << filename << endl;
        return;
    }

    ofs.write(reinterpret_cast<const char*>(&nextBuildingId), sizeof(nextBuildingId));
    ofs.write(reinterpret_cast<const char*>(&nextRoomId), sizeof(nextRoomId));
    ofs.write(reinterpret_cast<const char*>(&nextAttendantId), sizeof(nextAttendantId));
    ofs.write(reinterpret_cast<const char*>(&nextInstructorId), sizeof(nextInstructorId));
    ofs.write(reinterpret_cast<const char*>(&nextTAId), sizeof(nextTAId));
    ofs.write(reinterpret_cast<const char*>(&nextLabId), sizeof(nextLabId));

    saveMap(ofs, buildings);
    saveMap(ofs, rooms);
    saveMap(ofs, attendants);
    saveMap(ofs, instructors);
    saveMap(ofs, tas);
    saveMap(ofs, labSections);

    ofs.close();
    cout << "Data saved successfully to " << filename << endl;
}

void DataStore::loadData(const string& filename)
{
    ifstream ifs(filename, ios::binary);
    if (!ifs.is_open())
    {
        cout << "There is no data in file named: " << filename << ". Starting with empty file." << endl;
        return;
    }

    ifs.read(reinterpret_cast<char*>(&nextBuildingId), sizeof(nextBuildingId));
    ifs.read(reinterpret_cast<char*>(&nextRoomId), sizeof(nextRoomId));
    ifs.read(reinterpret_cast<char*>(&nextAttendantId), sizeof(nextAttendantId));
    ifs.read(reinterpret_cast<char*>(&nextInstructorId), sizeof(nextInstructorId));
    ifs.read(reinterpret_cast<char*>(&nextTAId), sizeof(nextTAId));
    ifs.read(reinterpret_cast<char*>(&nextLabId), sizeof(nextLabId));

    loadMap(ifs, buildings);
    loadMap(ifs, rooms);
    loadMap(ifs, attendants);
    loadMap(ifs, instructors);
    loadMap(ifs, tas);
    loadMap(ifs, labSections);

    ifs.close();
    cout << "Data loaded successfully from " << filename << endl;
}

uint32_t DataStore::create_building(const string& name)
{
    uint32_t id = nextBuildingId++;
    buildings[id] = Building(id, name);
    return id;
}

uint32_t DataStore::create_room(uint32_t buildingId, const string& name, uint32_t capacity)
{
    if (!exists(buildingId, buildings))
    {
        cerr << "Erro4! Building id " << buildingId << " not found." << endl;
        return 0;
    }
    uint32_t id = nextRoomId++;
    rooms[id] = Room(id, buildingId, name, capacity);
    return id;
}

uint32_t DataStore::create_attendant(const string& name, const string& email)
{
    uint32_t id = nextAttendantId++;
    attendants[id] = Attendant(id, name, email);
    return id;
}

uint32_t DataStore::create_instructor(const string& name, const string& email) 
{
    uint32_t id = nextInstructorId++;
    instructors[id] = Instructor(id, name, email);
    return id;
}

uint32_t DataStore::create_ta(const string& name, const string& email)
{
    uint32_t id = nextTAId++;
    tas[id] = TA(id, name, email);
    return id;
}

uint32_t DataStore::create_lab_section(const string& code, const string& sectionName, uint32_t instructorId) 
{
    if (!exists(instructorId, instructors)) 
    {
        cerr << "Error1 Instructor of id " << instructorId << " not found" << endl;
        return 0;
    }
    uint32_t id = nextLabId++;
    labSections[id] = LabSection(id, code, sectionName, instructorId);
    return id;
}

bool DataStore::assign_attendant_to_building(uint32_t buildingId, uint32_t attendantId)
{
    if (!exists(buildingId, buildings) || !exists(attendantId, attendants))
    {
        cerr << "Error: Invalid Building or Attendant ID." << endl;
        return false;
    }
    attendants[attendantId].assignBuilding(buildingId);
    return true;
}

bool DataStore::add_ta_to_lab(uint32_t labId, uint32_t taId)
{
    if (!exists(labId, labSections) || !exists(taId, tas))
    {
        cerr << "Error: Invalid Lab or TA ID." << endl;
        return false;
    }
    labSections[labId].addTA(taId);
    return true;
}

bool DataStore::add_schedule_entry(uint32_t labId, uint32_t roomId, int day, int start, int end)
{
    if (!exists(labId, labSections) || !exists(roomId, rooms))
    {
        cerr << "Error Invalid Lab or Room ID." << endl;
        return false;
    }
    ScheduleEntry entry(roomId, day, start, end);
    labSections[labId].addSchedule(entry);
    return true;
}


bool DataStore::add_timesheet_entry(uint32_t labId, int weekNum, const string& actualStart, const string& actualEnd, bool isMakeup)
{
    if (!exists(labId, labSections))
    {
        cerr << "Error! Invalid Lab id" << endl;
        return false;
    }
    TimeSheetEntry entry(weekNum, actualStart, actualEnd, isMakeup);
    labSections[labId].addTimeSheetEntry(entry);
    return true;
}


string DataStore::generateWeeklySchedule() const
{
    stringstream ss;
    ss << "\n--- COMPLETE WEEKLY LAB SCHEDULE ---\n";

    map<int, vector<string>> weeklySchedule;

    for (const auto& pair : labSections)
    {
        const LabSection& lab = pair.second;
        const Instructor* instructor = getInstructor(lab.getInstructorId());

        for (const auto& sch : lab.getSchedules())
        {
            const Room* room = getRoom(sch.roomId);

            string entry = "  [" + lab.getCourseCode() + " " + lab.getName() + "]: ";
            entry += timeIntToString(sch.startTime) + " - " + timeIntToString(sch.endTime) + " in ";
            entry += (room ? room->getName() : "Room N/A") + " (Building " + (room ? getBuilding(room->getBuildingId())->getName() : "N/A") + ")";
            entry += " | Instructor: " + (instructor ? instructor->getName() : "N/A");

            weeklySchedule[sch.dayOfWeek].push_back(entry);
        }
    }

    //output by day
    for (int day = 1; day <= 7; ++day)
    {
        if (!weeklySchedule[day].empty())
        {
            ss << "\n*** " << dayToString(day) << " ***\n";
            for (const auto& entry : weeklySchedule[day])
            {
                ss << entry << "\n";
            }
        }
    }

    if (weeklySchedule.empty())
    {
        ss << "No schedules found.\n";
    }

    ss << "\n------------------------------------\n";
    return ss.str();
}

string DataStore::generateFilledTimesheetForWeek(int weekNum) const
{
   stringstream ss;
    ss << "\n--- FILLED TIMESHEETS FOR WEEK " << weekNum << " ---\n";
    bool found = false;

    for (const auto& pair : labSections)
    {
        const LabSection& lab = pair.second;

        for (const auto& ts : lab.getTimeSheets())
        {
            if (ts.weekNumber == weekNum)
            {
                found = true;
                ss << "  [Lab: " << lab.getCourseCode() << " " << lab.getName() << "]: ";
                ss << "Actual Start: " << ts.actualStart << ", Actual End: " << ts.actualEnd;
                ss << (ts.isMakeup ? " (MAKEUP)" : "") << "\n";
            }
        }
    }

    if (!found)
    {
        ss << "No timesheets found for week " << weekNum << ".\n";
    }

    ss << "\n------------------------------------\n";
    return ss.str();
}

string DataStore::generateTimesheetForLabInSemester(uint32_t labId) const
{
    stringstream ss;
    const LabSection* lab = getLabSection(labId);

    if (!lab)
        return "Error! Lab id not found.";

    ss << "\n--- TIMESHEET SUMMARY FOR LAB: " << lab->getCourseCode() << " " << lab->getName() << " ---\n";

    double totalContactHours = 0.0;
    int totalLeaves = 0;

    map<int, int> scheduledSessionsCount; 
    map<int, int> filledSessionsCount; 

    for (const auto& sch : lab->getSchedules())
    {
        int expectedHours = (sch.endTime - sch.startTime) / 100;

        for (int week = 1; week <= 15; ++week)
        {
            scheduledSessionsCount[week]++;
            totalContactHours += expectedHours; //total scheduled hours
        }
    }

    ss << left << setw(15) << "Week #"
        << setw(20) << "Start Time"
        << setw(20) << "End Time"
        << setw(10) << "Makeup"
        << "\n";
    ss << string(65, '-') << "\n";

    for (const auto& ts : lab->getTimeSheets())
    {
        filledSessionsCount[ts.weekNumber]++;
        ss << left << setw(15) << ts.weekNumber
            << setw(20) << ts.actualStart
            << setw(20) << ts.actualEnd
            << setw(10) << (ts.isMakeup ? "Yes" : "No")
            << "\n";
    }

    for (int week = 1; week <= 15; ++week)
    {
        if (scheduledSessionsCount[week] > filledSessionsCount[week])
        {
            totalLeaves += (scheduledSessionsCount[week] - filledSessionsCount[week]);
        }
    }
    totalContactHours = lab->getTimeSheets().size() * 3.0;

    ss << "\n--- SUMMARY ---\n";
    ss << "Total Filled Sessions: " << lab->getTimeSheets().size() << "\n";
    ss << "Total Contact Hours: " << fixed << setprecision(1) << totalContactHours << " hours\n";
    ss << "Total Leaves: " << totalLeaves << "\n";
    ss << "\n------------------------------------\n";
    return ss.str();
}

void DataStore::loadSampleData()
{
    cout << "\nLoading sample data...\n";

    buildings.clear(); rooms.clear(); attendants.clear(); instructors.clear(); tas.clear(); labSections.clear();
    nextBuildingId = nextRoomId = nextAttendantId = nextInstructorId = nextTAId = nextLabId = 1;

    uint32_t b1 = create_building("block_computer_science");
    uint32_t b2 = create_building("block_meowmeow");
    uint32_t r1 = create_room(b1, "lab f201", 30);
    uint32_t r2 = create_room(b1, "lab f301", 25);
    uint32_t r3 = create_room(b2, "lab f307", 40);

    uint32_t att1 = create_attendant("attendant_meow1", "att_meow1@uni.edu");
    uint32_t att2 = create_attendant("attendnat_meow2", "att_meow2@uni.edu");

    assign_attendant_to_building(b1, att1);
    assign_attendant_to_building(b2, att2);

    uint32_t ins1 = create_instructor("instructor_meow1", "ins_meow1@uni.edu");
    uint32_t ins2 = create_instructor("instructor_meow1", "ins_meow2@uni.edu");
    uint32_t ta1 = create_ta("ta_meow1", "ta_meow1@uni.edu");
    uint32_t ta2 = create_ta("ta_meow2", "ta_meow2@uni.edu");

    uint32_t lab1 = create_lab_section("cs101l", "a1", ins1);
    uint32_t lab2 = create_lab_section("mm201l", "b1", ins2);

    add_ta_to_lab(lab1, ta1);
    add_ta_to_lab(lab1, ta2);
    add_ta_to_lab(lab2, ta2);

    add_schedule_entry(lab1, r1, 2, 830, 1130); 
    add_schedule_entry(lab2, r3, 4, 230, 530); 

    add_timesheet_entry(lab1, 10, "8:30 AM", "11:30 AM");
    add_timesheet_entry(lab2, 10, "2:30 PM", "5:30 PM"); 

    add_timesheet_entry(lab1, 12, "10:00 AM", "12:00 PM", true); //adding a makeup

    cout << "Sample data loaded .\n";
}