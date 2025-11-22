#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include <vector>

using namespace std;

// used as a base class for all possible items in lms
class Item
{
protected:
    uint32_t id;
    string name;

public:
    Item() : id(0), name("None") {}
    Item(uint32_t id, const std::string& name) : id(id), name(name) {}
    virtual ~Item() = default;

    uint32_t getId() const { return id; }
    string getName() const { return name; }

    //binary filing helpers
    virtual void save(ofstream& ofs) const = 0;
    virtual void load(ifstream& ifs) = 0;

    void saveString(ofstream& ofs, const string& str) const
    {
        size_t len = str.length();
        ofs.write(reinterpret_cast<const char*>(&len), sizeof(len));
        ofs.write(str.c_str(), len);
    }

    void loadString(ifstream& ifs, string& str)
    {
        size_t len = 0;
        ifs.read(reinterpret_cast<char*>(&len), sizeof(len));
        if (len > 0)
        {
            str.resize(len);
            ifs.read(&str[0], len);
        }
        else
            str = "";
    }
};