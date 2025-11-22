#include "storage.h"
#include <limits> 

void displayMenu()
{
  cout << "\n======================================\n";
  cout << "  LABS MANAGEMENT SYSTEM \n";
  cout << "======================================\n";
  cout << " 1. Add Building \n";
  cout << " 2. Add Room \n";
  cout << " 3. Add Attendant \n";
  cout << " 4. Assign Attendant to Building \n";
  cout << " 5. Add Instructor \n";
  cout << " 6. Add TA \n";
  cout << " 7. Create Lab Section \n";
  cout << " 8. Add TA to Lab \n";
  cout << " 9. Add Schedule Entry to Lab \n";
  cout << "10. Attendant: Add Timesheet Entry to Lab\n";
  cout << "11. Generate: Complete Weekly Schedule \n";
  cout << "12. Generate: Filled Timesheet for Week \n";
  cout << "13. Generate: Timesheet for Lab in Semester \n";
  cout << "14. Save & Exit\n";
  cout << "15. Load Sample Data \n";
  cout << " 0. Exit without saving\n";
  cout << "--------------------------------------\n";
  cout << "Enter choice: ";
}

void clearInput()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main()
{
    DataStore ds;
    int choice = -1;

    while (choice != 0 && choice != 14)
    {
        displayMenu();
        if (!(cin >> choice))
        {
            cerr << "\nInvalid input. Please enter a number.\n";
            clearInput();
            continue;
        }

        uint32_t id, bId, rId, aId, iId, tId, lId, capacity;
        string name, email, code, sName, actualStart, actualEnd;
        int day, start, end, weekNum;
        char isMakeupChar;
        bool result;

        switch (choice)
        {
        case 1:
            cout << "Enter Building Name: "; clearInput(); getline(cin, name);
            id = ds.create_building(name);
            cout << "Building created with id: " << id << "\n";
            break;
        case 2:
            cout << "Enter Building ID: "; cin >> bId;
            cout << "Enter Room Name: "; clearInput(); getline(cin, name);
            cout << "Enter Capacity: "; cin >> capacity;
            id = ds.create_room(bId, name, capacity);
            cout << (id > 0 ? "Room created with id: " + to_string(id) : "Failed to create room.") << "\n";
            break;
        case 3:
            cout << "Enter Attendant Name: "; clearInput(); getline(cin, name);
            cout << "Enter Attendant Email: "; getline(cin, email);
            id = ds.create_attendant(name, email);
            cout << "Attendant created with ID: " << id << "\n";
            break;
        case 4: 
            cout << "Enter Building ID: "; cin >> bId;
            cout << "Enter Attendant ID: "; cin >> aId;
            result = ds.assign_attendant_to_building(bId, aId);
            cout << (result ? "Assignment successful." : "Assignment failed.") << "\n";
            break;
        case 5: 
            cout << "Enter Instructor Name: "; clearInput(); getline(cin, name);
            cout << "Enter Instructor Email: "; getline(cin, email);
            id = ds.create_instructor(name, email);
            cout << "Instructor created with ID: " << id << "\n";
            break;
        case 6: 
            cout << "Enter TA Name: "; clearInput(); getline(cin, name);
            cout << "Enter TA Email: "; getline(cin, email);
            id = ds.create_ta(name, email);
            cout << "TA created with ID: " << id << "\n";
            break;
        case 7: 
        { 
            cout << "Enter Course Code (e.g., CS101L): "; clearInput(); getline(cin, code);
            cout << "Enter Section Name (e.g., A1): "; getline(cin, sName);
            cout << "Enter Instructor ID: "; cin >> iId;
            id = ds.create_lab_section(code, sName, iId);
            cout << (id > 0 ? "Lab Section created with ID: " + to_string(id) : "Failed to create lab section.") << "\n";
            break;
        }
        case 8:
            cout << "Enter Lab ID: "; cin >> lId;
            cout << "Enter TA ID: "; cin >> tId;
            result = ds.add_ta_to_lab(lId, tId);
            cout << (result ? "TA assigned to lab." : "Failed to assign TA.") << "\n";
            break;
        case 9:
            cout << "Enter Lab ID: "; cin >> lId;
            cout << "Enter Room ID: "; cin >> rId;
            cout << "Enter Day of Week (1=Mon, 7=Sun): "; cin >> day;
            cout << "Enter Start Time (HHMM, e.g., 0900): "; cin >> start;
            cout << "Enter End Time (HHMM, e.g., 1100): "; cin >> end;
            result = ds.add_schedule_entry(lId, rId, day, start, end);
            cout << (result ? "Schedule added." : "Failed to add schedule.") << "\n";
            break;
        case 10: 
            cout << "Enter Lab ID: "; cin >> lId;
            cout << "Enter Week Number: "; cin >> weekNum;
            cout << "Enter Actual Start Time (e.g., 9:00 AM): "; clearInput(); getline(cin, actualStart);
            cout << "Enter Actual End Time (e.g., 11:30 AM): "; getline(cin, actualEnd);
            cout << "Is this a Makeup lab? (y/n): "; cin >> isMakeupChar;
            result = ds.add_timesheet_entry(lId, weekNum, actualStart, actualEnd, (isMakeupChar == 'y' || isMakeupChar == 'Y'));
            cout << (result ? "Timesheet entry added." : "Failed to add timesheet entry.") << "\n";
            break;
        case 11:
            cout << ds.generateWeeklySchedule();
            break;
        case 12: 
            cout << "Enter Week Number: "; cin >> weekNum;
            cout << ds.generateFilledTimesheetForWeek(weekNum);
            break;
        case 13: 
            cout << "Enter Lab id: "; cin >> lId;
            cout << ds.generateTimesheetForLabInSemester(lId);
            break;
        case 14:
            ds.saveData();
            std::cout << "Exiting system.\n";
            break;
        case 15: 
            ds.loadSampleData();
            break;
        case 0: 
            cout << "Exiting system without saving.\n";
            break;
        default:
            cout << "Invalid choice. Please try again.\n";
            break;
        }
    }

    return 0;
}