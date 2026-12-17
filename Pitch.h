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

#ifndef PITCH_H
#define PITCH_H

#include <string>
#include "Enums.h"
using namespace std;


class Pitch{
private:
    int pitchId;
    string name;
    string area;
    PitchSize size;
    double pricePerHour;

public:
    Pitch();
    Pitch(int pitchId, const string& name, const string& area, PitchSize size, double pricePerHour);

    int getPitchId() const;
    string getName() const;
    string getArea() const;
    PitchSize getSize() const;
    double getPricePerHour() const;
    void setName(const string& name);
    void setArea(const string& area);
    void setSize(PitchSize size);
    void setPricePerHour(double pricePerHour);

    void displayPitch() const;
};


#endif
