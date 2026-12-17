/* 
 * ====================================================================
 *  CS211 / SCS213 - C++ OOP Term Project - Version 2: GoFoo
 *  Team Members (Full Name - ID):
 *    1. [Mohamed Nasser Mahmoud ] ->     [78250244]
 *    2. [Omar Abdel Hakim Mustafa] ->    [78250162]
 *    3. [Eyad Sodod Nabil]    ->         [78250011]
 *    4. [Mohammed Ibrahim Mohammed] ->   [78250205]
 *    5. [Mohamed Ahmed Abdel Maqsoud] -> [78250206]
 * ====================================================================
*/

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
