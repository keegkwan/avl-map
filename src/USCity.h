#ifndef USCITY_H
#define USCITY_H

#include <string>

class USCity {
public:
    std::string city;
    std::string state;
    std::string county;
    std::string lat;
    std::string lng;

    USCity() = default;

    USCity(const std::string& city,
           const std::string& state,
           const std::string& county,
           const std::string& lat,
           const std::string& lng)
        : city(city), state(state), county(county), lat(lat), lng(lng) {}
};

#endif