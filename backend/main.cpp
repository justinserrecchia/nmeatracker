#include <iostream>
#include <fstream>
#include <string>
#include <string_view>
#include <vector>
#include <iomanip>
#include <exception>
#include <unordered_map>

#include "parser.h"

int main() {

    // Open file
    std::ifstream file("samples/New_England_Buzzards_Bay_Synthetic.log");

    // Check if opened successfully
    if (!file.is_open()) {
        std::cerr << "Failed to open the file." << std::endl;
        return 1;
    }

    std::vector<Coordinates> route;
    std::unordered_map<std::string, std::optional<double>> speedBySecond;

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

        // process PGN 129025 (Position, Rapid Update) messages
        if (col3 == "129025") {
            std::string payload = extractPayload(line);

            try {
                Coordinates location = splitIntoLocationFields(payload);

                // Extract the timestamp from the first column.
                location.timestamp = line.substr(0, c1);

                // Skip unavailable or out-of-range coordinates.
                if (location.latitude >= -90 && location.latitude <= 90 &&
                    location.longitude >= -180 && location.longitude <= 180) {
                    route.push_back(location);
                }
            } catch (const std::exception& error) {
                std::cerr << "Skipping message: " << error.what() << '\n';
            }
        }

        // Process PGN 129026 (Course and Speed Over Ground, Rapid Update).
        if (col3 == "129026") {
            try {
                std::optional<double> speed = convertToSpeedFields(extractPayload(line));

                // The sample records position and speed separately within the same second.
                std::string second = line.substr(0, c1).substr(0, 19);
                if (speed) *speed *= 2.23694; // m/s to mph
                speedBySecond[second] = speed;
            } catch (const std::exception& error) {
                std::cerr << "Skipping message: " << error.what() << '\n';
            }
        }
    }

    // Match the position and speed messages after reading the full log.
    for (Coordinates& location : route) {
        auto reading = speedBySecond.find(location.timestamp.substr(0, 19));
        if (reading != speedBySecond.end()) {
            location.speed = reading->second;
        }
    }

    std::ofstream output("../frontend/public/route.json");

    if (!output.is_open()) {
        std::cerr << "Failed to create route.json\n";
        return 1;
    }

    // preserve coordinate precision to 7 decimals  , then start array
    output << std::fixed << std::setprecision(7);
    output << "[\n";

    // write each position as a json object
    for (size_t i = 0; i < route.size(); i++) {
        output << "  {\n"
        << "    \"timestamp\": \"" << route[i].timestamp << "\",\n"
        << "    \"latitude\": " << route[i].latitude << ",\n"
        << "    \"longitude\": " << route[i].longitude << ",\n"
        << "    \"speed\": ";
        if (route[i].speed) {
            output << *route[i].speed;
        } else {
            output << "null";
        }
        output << "\n  }";

        // separate objects with commas, except last object
        if (i + 1 < route.size()) {
            output << ",";
        }

        output << "\n";
    }

    // close json array and finish writing
    output << "]\n";
    output.close();

    // check for errors in file writing
    if (!output) {
        std::cerr << "Failed to finish writing route.json\n";
        return 1;
    }

    // display total number positions saved
    std::cout << "Saved " << route.size() << " positions\n";

    file.close();
    return 0;
}
