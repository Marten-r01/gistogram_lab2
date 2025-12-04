#pragma once
#include <string>
#include <sstream>
using namespace std;
class Bin {
private:
    int start_age;  
    int end_age;    
    int count;      
public:
    Bin() : start_age(0), end_age(0), count(0) {}

    Bin(int start, int end, int count)
        : start_age(start), end_age(end), count(count) {}

    int getStart() const { return start_age; }
    int getEnd() const { return end_age; }
    int getCount() const { return count; }

    bool contains(int age) const {
        return age >= start_age && age <= end_age;
    }

    void increment() { ++count; }

    void resetCount() { count = 0; }

    string getRangeString() const {
        stringstream ss;
        ss << "[" << start_age << "-" << end_age << "]";
        return ss.str();
    }  
    string toString() const {
        
            stringstream ss;
        ss << start_age << "-" << end_age << ": " << count << " чел.";
        return ss.str();
    }
   
};