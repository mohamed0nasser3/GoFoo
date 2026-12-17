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

#include "TimeSlot.h"


TimeSlot::TimeSlot(){
    day = Weekday::SATURDAY;
    hour = 8;
}

TimeSlot::TimeSlot(Weekday d, int h):day(d), hour(h) {}

Weekday TimeSlot::getDay() const{
    return day;
}

int TimeSlot::getHour() const{
    return hour;
}

void TimeSlot::setDay(Weekday d){day = d;}

void TimeSlot::setHour(int h){hour = h;}


bool TimeSlot::isValid() const {
    if (hour < 8 || hour > 23) {
        return false;
    }

    switch (day) {
        case Weekday::SATURDAY:
        case Weekday::SUNDAY:
        case Weekday::MONDAY:
        case Weekday::TUESDAY:
        case Weekday::WEDNESDAY:
        case Weekday::THURSDAY:
        case Weekday::FRIDAY:
            return true;
        default:
            return false;
    }
}

bool TimeSlot::operator==(const TimeSlot& other) const{
    return (day == other.day && hour == other.hour);
}

string TimeSlot::toString() const {
    return weekdayToString(day) + " " + to_string(hour) + ":00";
}
