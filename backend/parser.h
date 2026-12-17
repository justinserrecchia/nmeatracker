#pragma once

#include <string>

struct Coordinates {
    double latitude;
    double longitude;
    std::string timestamp;
};

double decodeLocationData(const std::string& rawData);

std::string extractPayload(const std::string& line);

Coordinates splitIntoLocationFields(const std::string& payload);