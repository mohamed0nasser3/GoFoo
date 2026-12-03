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


bool TimeSlot::isValid() const{
    if(hour >= 8 && hour <= 23){
        return true;
    }
    else{
        return false;
    }
}

bool TimeSlot::operator==(const TimeSlot& other) const{
    return (day == other.day && hour == other.hour);
}

std::string TimeSlot::toString() const {
    return weekdayToString(day) + " " + std::to_string(hour) + ":00";
}
