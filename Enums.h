#ifndef ENUMS_H
#define ENUMS_H
#include <string>


enum class PitchSize {FIVE , SEVEN , ELEVEN};

inline std::string pitchSizeToString(PitchSize sizes) {
    switch (sizes) {
        case PitchSize::FIVE: return "5-a-side" ;
        case PitchSize::SEVEN: return "7-a-side" ;
        case PitchSize::ELEVEN: return "11-a-side" ;
        default: return "Unknown" ;
    }
}

inline PitchSize stringToPitchSize(const std::string & num){
    if (num == "1" || num == "5" || num == "FIVE" || num == "Five" || num == "five")
        return PitchSize::FIVE;
    if (num == "2" || num == "7" || num == "SEVEN" || num == "Seven" || num == "seven")
        return PitchSize::SEVEN;
    if (num == "3" || num == "11" || num == "ELEVEN" || num == "Eleven" || num == "eleven")
        return PitchSize::ELEVEN;
    return PitchSize::FIVE;
}


enum class PlayerPosition{GOALKEEPER , DEFENDER , MIDFIELDER , FORWARD};

inline std::string playerPositionToString(PlayerPosition position) {
    switch (position) {
        case PlayerPosition::GOALKEEPER: return "Goalkeeper" ;
        case PlayerPosition::DEFENDER: return "Defender" ;
        case PlayerPosition::MIDFIELDER: return "Midfielder" ;
        case PlayerPosition::FORWARD: return "Forward" ;
        default: return "Unknown" ;
    }
}

inline PlayerPosition stringToPlayerPosition(const std::string & pos){
    if (pos == "1" || pos == "GOALKEEPER" || pos == "Goalkeeper" || pos == "goalkeeper")
        return PlayerPosition::GOALKEEPER;
    if (pos == "2" || pos == "DEFENDER" || pos == "Defender" || pos == "defender")
        return PlayerPosition::DEFENDER;
    if (pos == "3" || pos == "MIDFIELDER" || pos == "Midfielder" || pos == "midfielder")
        return PlayerPosition::MIDFIELDER;
    if (pos == "4" || pos == "FORWARD" || pos == "Forward" || pos == "forward")
        return PlayerPosition::FORWARD;
    return PlayerPosition::FORWARD;
}

enum class Weekday{SATURDAY , SUNDAY , MONDAY , TUESDAY , WEDNESDAY , THURSDAY , FRIDAY};

inline std::string weekdayToString(Weekday days) {
    switch (days) {
        case Weekday::SATURDAY: return "Saturday" ;
        case Weekday::SUNDAY: return "Sunday" ;
        case Weekday::MONDAY: return "Monday" ;
        case Weekday::TUESDAY: return "Tuesday" ;
        case Weekday::WEDNESDAY: return "Wednesday" ;
        case Weekday::THURSDAY: return "Thursday" ;
        case Weekday::FRIDAY: return "Friday" ;
        default: return "Unknown" ;
    }
}

inline Weekday stringToWeekday(const std::string & day){
    if (day == "1" || day == "SATURDAY" || day == "Saturday" || day == "saturday")
        return Weekday::SATURDAY;
    if (day == "2" || day == "SUNDAY" || day == "Sunday" || day == "sunday")
        return Weekday::SUNDAY;
    if (day == "3" || day == "MONDAY" || day == "Monday" || day == "monday")
        return Weekday::MONDAY;
    if (day == "4" || day == "TUESDAY" || day == "Tuesday" || day == "tuesday")
        return Weekday::TUESDAY;
    if (day == "5" || day == "WEDNESDAY" || day == "Wednesday" || day == "wednesday")
        return Weekday::WEDNESDAY;
    if (day == "6" || day == "THURSDAY" || day == "Thursday" || day == "thursday")
        return Weekday::THURSDAY;
    if (day == "7" || day == "FRIDAY" || day == "Friday" || day == "friday")
        return Weekday::FRIDAY;
    return Weekday::SATURDAY;
}

enum class BookingStatus {CONFIRMED , CANCELLED};

inline std::string bookingStatusToString(BookingStatus status) {
    switch (status) {
        case BookingStatus::CONFIRMED: return "Confirmed";
        case BookingStatus::CANCELLED: return "Cancelled";
        default: return "Unknown";
    }
}

inline BookingStatus stringToBookingStatus(const std::string& str) {
    if (str == "1" || str == "CONFIRMED" || str == "Confirmed" || str == "confirmed")
        return BookingStatus::CONFIRMED;
    if (str == "2" || str == "CANCELLED" || str == "Cancelled" || str == "cancelled")
        return BookingStatus::CANCELLED;
    return BookingStatus::CONFIRMED;
}


#endif
