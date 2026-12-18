#pragma once

#include <string>
#include <optional>

struct Coordinates {
    double latitude;
    double longitude;
    std::string timestamp;
    std::optional<double> speed;
};

double decodeLocationData(const std::string& rawData);

std::string extractPayload(const std::string& line);

Coordinates splitIntoLocationFields(const std::string& payload);

std::optional<double> convertToSpeedFields(const std::string& payload);