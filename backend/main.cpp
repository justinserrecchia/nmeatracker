#include <iostream>
#include <fstream>
#include <string>
#include <string_view>
#include <bit>
#include <cstdint>
#include <vector>
#include <iomanip>
#include <stdexcept>

struct Coordinates {
    double latitude;
    double longitude;
};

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

    return Coordinates{decodedLatitude, decodedLongitude};
}
        

int main() {

    // Open file
    std::ifstream file("samples/New_England_Buzzards_Bay_Synthetic.log");

    // Check if opened successfully
    if (!file.is_open()) {
        std::cerr << "Failed to open the file." << std::endl;
        return 1;
    }

    std::vector<Coordinates> route;

    // Read and print each line
    std::string line;
    while (std::getline(file, line)) {
        
        size_t c1 = line.find(',');
        if (c1 == std::string::npos) {
            std::cerr << "Invalid line format: " << line << std::endl;
            continue;
        }

        size_t c2 = line.find(',', c1 + 1);
        if (c2 == std::string::npos) {
            std::cerr << "Invalid line format: " << line << std::endl;
            continue;
        }

        size_t c3 = line.find(',', c2 + 1);

        size_t start = c2 + 1;
        size_t length = (c3 == std::string::npos) ? std::string::npos : c3 - start;
        std::string_view col3 = std::string_view(line).substr(start, length);

        if (col3 == "129025") {
            std::string payload = extractPayload(line);

            try {
                Coordinates location = splitIntoLocationFields(payload);

                // Skip unavailable or out-of-range coordinates.
                if (location.latitude >= -90 && location.latitude <= 90 &&
                    location.longitude >= -180 && location.longitude <= 180) {
                    route.push_back(location);
                }
            } catch (const std::exception& error) {
                std::cerr << "Skipping message: " << error.what() << '\n';
            }
        }
    }

    std::ofstream output("../frontend/public/route.json");

    if (!output.is_open()) {
        std::cerr << "Failed to create route.json\n";
        return 1;
    }

    output << std::fixed << std::setprecision(7);
    output << "[\n";

    for (size_t i = 0; i < route.size(); i++) {
        output << "  [" << route[i].latitude
            << ", " << route[i].longitude << "]";

        if (i + 1 < route.size()) {
            output << ",";
        }

        output << "\n";
    }

    output << "]\n";
    output.close();

    if (!output) {
        std::cerr << "Failed to finish writing route.json\n";
        return 1;
    }

    std::cout << "Saved " << route.size() << " positions\n";

    file.close();
    return 0;
}
