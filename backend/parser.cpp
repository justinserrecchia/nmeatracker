#include "parser.h"

#include <iostream>
#include <string>
#include <cstdint>
#include <stdexcept>
#include <sstream>

double decodeLocationData(const std::string& rawData) {
    std::uint32_t combined = 0;
    size_t start = 0;

    for (int i = 0; i < 4; i++) {
        size_t end = rawData.find(',', start);

        // The fourth byte ends at the end of the string.
        if (end == std::string::npos) {
            if (i != 3) {
                std::cerr << "Missing coordinate bytes\n";
                return 0.0;
            }
            end = rawData.size();
        }

        // Extract one byte, such as "f4", and parse it as hexadecimal.
        std::string byteText = rawData.substr(start, end - start);
        std::uint32_t byteValue = std::stoul(byteText, nullptr, 16);

        // Put each byte into its little-endian position.
        combined |= byteValue << (i * 8);

        start = end + 1;
    }

    // Interpret the assembled value as signed to support negative coordinates.
    std::int64_t signedValue = combined;
    if (combined >= 0x80000000u) {
        signedValue -= 0x100000000LL;
    }

    return static_cast<double>(signedValue) / 10000000.0;
}



// Read one full log line by reference; return text for printing.
std::string extractPayload(const std::string& line) {
    size_t commaPos = 0; 

    for (int i = 0; i < 6; i++) {
        commaPos = line.find(',', commaPos);

        if (commaPos == std::string::npos) {
            std::cerr << "Invalid line format" << std::endl;
            return "";
        }

        commaPos++;
    }
    return line.substr(commaPos);
}



Coordinates splitIntoLocationFields(const std::string& payload) {
    size_t commaPos = 0;
    size_t byteStart = 0;

    std::string latitude;
    std::string longitude;
    for (int i = 0; i < 8; i++) {
        commaPos = payload.find(',', byteStart);

        if (commaPos == std::string::npos) {
            if (i != 7) {
                std::cerr << "Invalid line format" << std::endl;
                throw std::runtime_error("Invalid location data");
            }
            commaPos = payload.size(); // Last byte ends at the end of the string.
        }

        // Add the current field to the latitude

        if (i < 4) {
           latitude += payload.substr(byteStart, commaPos - byteStart); 
           if (i < 3) latitude += ",";
        } else {
            longitude += payload.substr(byteStart, commaPos - byteStart);
            if (i < 7) longitude += ",";
        }
        
        byteStart = commaPos + 1;
    }

    double decodedLatitude = decodeLocationData(latitude);
    double decodedLongitude = decodeLocationData(longitude);


    // return a struct containing long and lat as doubles

    return Coordinates{decodedLatitude, decodedLongitude, "", std::nullopt};
}

std::optional<double> convertToSpeedFields(const std::string& payload) {
    std::istringstream bytes(payload);
    std::string field;
    std::uint16_t combined = 0;

    // PGN 129026 stores SOG in bytes 4 and 5 (zero-based).
    for (int i = 0; i < 8; i++) {
        if (!std::getline(bytes, field, ',') ||
            field.size() != 2 ||
            field.find_first_not_of("0123456789abcdefABCDEF") != std::string::npos) {
            throw std::runtime_error("Invalid speed data");
        }

        // Assemble the unsigned little-endian speed value.
        if (i == 4 || i == 5) {
            combined |= std::stoul(field, nullptr, 16) << ((i - 4) * 8);
        }
    }

    if (bytes.peek() != EOF || payload.back() == ',') {
        throw std::runtime_error("Invalid speed data");
    }

    // Reserved, error and unavailable values are not actual speeds.
    if (combined >= 0xfffd) {
        return std::nullopt;
    }

    // Convert the raw value to meters per second.
    return combined * 0.01;
}
