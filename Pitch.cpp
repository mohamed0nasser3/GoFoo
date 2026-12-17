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

#include "Pitch.h"
#include <iostream>
#include <iomanip>


Pitch::Pitch() {
    pitchId = 0;
    name = "";
    area = "";
    size = PitchSize::FIVE;
    pricePerHour = 0.0;
}

Pitch::Pitch(int id, const string& n, const string& a, PitchSize s, double price)
    : pitchId(id), name(n), area(a), size(s), pricePerHour(price) {}

int Pitch::getPitchId() const {
    return pitchId;
}

string Pitch::getName() const {
    return name;
}

string Pitch::getArea() const {
    return area;
}

PitchSize Pitch::getSize() const {
    return size;
}

double Pitch::getPricePerHour() const {
    return pricePerHour;
}

void Pitch::setName(const std::string& n) {
    name = n;
}

void Pitch::setArea(const std::string& a) {
    area = a;
}

void Pitch::setSize(PitchSize s) {
    size = s;
}

void Pitch::setPricePerHour(double price) {
    pricePerHour = price;
}

void Pitch::displayPitch() const {
    cout << pitchId << " | "
         << name << " | "
         << area << " | "
         << pitchSizeToString(size) << " | "
         << fixed << setprecision(2) << pricePerHour << " EGP/hour"
         << endl;
}
