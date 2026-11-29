#include "Cottage.h"
#include <iostream>

Cottage::Cottage() : locations(0), locationCount(0) {
}

Cottage::Cottage(const Cottage& other) : locations(other.locations), locationCount(other.locationCount) {
}

Cottage& Cottage::operator=(const Cottage& other) {
    if (this != &other) {
        locations = other.locations;
        locationCount = other.locationCount;
    }
    return *this;
}

Cottage::~Cottage() {
}

void Cottage::addLocation(const Location& newLocation) {
    if (locationCount == 0) {
        locations = DynamicArray<Location>(7);
    }
    if (locationCount >= locations.getSize()) {
        DynamicArray<Location> expanded(locations.getSize() * 2);
        for (int i = 0; i < locationCount; ++i) {
            expanded[i] = locations[i];
        }
        locations = expanded;
    }
    locations[locationCount] = newLocation;
    locationCount++;
}

void Cottage::showLocations() const {
    std::cout << "\n===== Location Menu =====\n";
    for (int i = 0; i < locationCount; ++i) {
        std::cout << "[" << (i + 1) << "] " << locations[i].name;
        if (locations[i].searched) {
            std::cout << " - Searched\n";
        } else {
            std::cout << " - Not Searched\n";
        }
    }
    std::cout << "========================\n";
}

void Cottage::searchLocation(int index) {
    if (index < 0 || index >= locationCount) {
        throw std::out_of_range("Location index is invalid.");
    }
    locations[index].searched = true;
}

bool Cottage::isLocationSearched(int index) const {
    if (index < 0 || index >= locationCount) {
        return false;
    }
    return locations[index].searched;
}

DynamicArray<std::string> Cottage::getLocationNames() const {
    DynamicArray<std::string> names;
    for (int i = 0; i < locationCount; ++i) {
        names.pushBack(locations[i].name);
    }
    return names;
}

int Cottage::getLocationCount() const {
    return locationCount;
}

const Location& Cottage::getLocationAt(int index) const {
    if (index < 0 || index >= locationCount) {
        throw std::out_of_range("Location index is invalid.");
    }
    return locations[index];
}

void Cottage::setLocationDetails(int index, int boardPosition, char letter) {
    if (index < 0 || index >= locationCount) {
        throw std::out_of_range("Location index is invalid.");
    }
    locations[index].boardPosition = boardPosition;
    locations[index].letter = letter;
}

void Cottage::resetSearchedLocations() {
    for (int i = 0; i < locationCount; ++i) {
        locations[i].searched = false;
    }
}
