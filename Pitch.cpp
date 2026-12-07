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

Pitch::Pitch(int id, const :string& n, const string& a, PitchSize s, double price)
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
    string sizeStr;
    switch (size) {
        case PitchSize::FIVE:   sizeStr = "5-a-side"; break;
        case PitchSize::SEVEN:  sizeStr = "7-a-side"; break;
        case PitchSize::ELEVEN: sizeStr = "11-a-side"; break;
        default:                sizeStr = "Unknown"; break;
    }

    cout << pitchId << " | "
         << name << " | "
         << area << " | "
         << sizeStr << " | "
         << fixed << setprecision(2) << pricePerHour << " EGP/hour"
         << endl;
}
