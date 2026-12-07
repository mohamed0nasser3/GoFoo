#ifndef TIMESLOT_H
#define TIMESLOT_H

#include <string>
#include "Enums.h"
using namespace std;


class TimeSlot{
private:
    Weekday day;
    int hour;
public:
    TimeSlot();
    TimeSlot(Weekday day, int hour);

    Weekday getDay() const;
    int getHour() const;
    void setDay(Weekday day);
    void setHour(int hour);

    bool isValid() const;
    bool operator==(const TimeSlot& other) const;
    string toString() const;
};


#endif
\
