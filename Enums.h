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

#ifndef ENUMS_H
#define ENUMS_H
#include <string>
using namespace std;


enum class PitchSize {FIVE , SEVEN , ELEVEN};

inline string pitchSizeToString(PitchSize sizes) {
    switch (sizes) {
        case PitchSize::FIVE:   return "5-a-side";
        case PitchSize::SEVEN:  return "7-a-side";
        case PitchSize::ELEVEN: return "11-a-side";
        default:                return "Unknown";
    }
}

inline PitchSize stringToPitchSize(const string& num) {
    if (num == "5-a-side" || num == "FIVE" || num == "5")   return PitchSize::FIVE;
    if (num == "7-a-side" || num == "SEVEN" || num == "7")  return PitchSize::SEVEN;
    if (num == "11-a-side" || num == "ELEVEN" || num == "11") return PitchSize::ELEVEN;
    return PitchSize::FIVE;
}

enum class PlayerPosition{GOALKEEPER , DEFENDER , MIDFIELDER , FORWARD};

inline string playerPositionToString(PlayerPosition position) {
    switch (position) {
        case PlayerPosition::GOALKEEPER: return "Goalkeeper";
        case PlayerPosition::DEFENDER:   return "Defender";
        case PlayerPosition::MIDFIELDER: return "Midfielder";
        case PlayerPosition::FORWARD:    return "Forward";
        default:                         return "Unknown";
    }
}

inline PlayerPosition stringToPlayerPosition(const string& pos) {
    if (pos == "Goalkeeper" || pos == "GOALKEEPER") return PlayerPosition::GOALKEEPER;
    if (pos == "Defender"   || pos == "DEFENDER")   return PlayerPosition::DEFENDER;
    if (pos == "Midfielder" || pos == "MIDFIELDER") return PlayerPosition::MIDFIELDER;
    if (pos == "Forward"    || pos == "FORWARD")    return PlayerPosition::FORWARD;
    return PlayerPosition::MIDFIELDER;
}

enum class Weekday{SATURDAY , SUNDAY , MONDAY , TUESDAY , WEDNESDAY , THURSDAY , FRIDAY};

inline string weekdayToString(Weekday days) {
    switch (days) {
        case Weekday::SATURDAY:  return "Saturday";
        case Weekday::SUNDAY:    return "Sunday";
        case Weekday::MONDAY:    return "Monday";
        case Weekday::TUESDAY:   return "Tuesday";
        case Weekday::WEDNESDAY: return "Wednesday";
        case Weekday::THURSDAY:  return "Thursday";
        case Weekday::FRIDAY:    return "Friday";
        default:                 return "Unknown";
    }
}

inline Weekday stringToWeekday(const string& day) {
    if (day == "Saturday"  || day == "SATURDAY")  return Weekday::SATURDAY;
    if (day == "Sunday"    || day == "SUNDAY")    return Weekday::SUNDAY;
    if (day == "Monday"    || day == "MONDAY")    return Weekday::MONDAY;
    if (day == "Tuesday"   || day == "TUESDAY")   return Weekday::TUESDAY;
    if (day == "Wednesday" || day == "WEDNESDAY") return Weekday::WEDNESDAY;
    if (day == "Thursday"  || day == "THURSDAY")  return Weekday::THURSDAY;
    if (day == "Friday"    || day == "FRIDAY")    return Weekday::FRIDAY;
    return Weekday::SATURDAY;
}

enum class BookingStatus {CONFIRMED , CANCELLED};

inline string bookingStatusToString(BookingStatus status) {
    switch (status) {
        case BookingStatus::CONFIRMED: return "Confirmed";
        case BookingStatus::CANCELLED: return "Cancelled";
        default:                       return "Unknown";
    }
}

inline BookingStatus stringToBookingStatus(const string& stat) {
    if (stat == "Confirmed" || stat == "CONFIRMED") return BookingStatus::CONFIRMED;
    if (stat == "Cancelled" || stat == "CANCELLED") return BookingStatus::CANCELLED;
    return BookingStatus::CONFIRMED;
}

#endif
