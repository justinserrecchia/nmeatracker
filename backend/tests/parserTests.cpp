#include "../parser.h"

#include <cassert>
#include <cmath>
#include <exception>
#include <iostream>

int main() {
    // One-byte and two-byte little-endian speeds, in meters per second.
    assert(convertToSpeedFields("00,fc,5c,3d,00,00,ff,ff").value() == 0.0);
    assert(std::abs(convertToSpeedFields("00,fc,5c,3d,64,00,ff,ff").value() - 1.0) < 1e-9);
    assert(std::abs(convertToSpeedFields("00,fc,5c,3d,2c,01,ff,ff").value() - 3.0) < 1e-9);
    assert(std::abs(convertToSpeedFields("00,fc,5c,3d,00,01,ff,ff").value() - 2.56) < 1e-9);

    // Unavailable and reserved values must not be displayed as real speeds.
    assert(!convertToSpeedFields("00,fc,5c,3d,ff,ff,ff,ff"));
    assert(!convertToSpeedFields("00,fc,5c,3d,fe,ff,ff,ff"));
    assert(!convertToSpeedFields("00,fc,5c,3d,fd,ff,ff,ff"));

    const char* malformed[] = {
        "00,fc,5c,3d,64",
        "00,fc,5c,3d,gg,00,ff,ff",
        "00,fc,5c,3d,100,00,ff,ff",
        "00,fc,5c,3d,64,00,ff,ff,00"
    };
    for (const char* payload : malformed) {
        bool rejected = false;
        try {
            convertToSpeedFields(payload);
        } catch (const std::exception&) {
            rejected = true;
        }
        assert(rejected);
    }

    std::cout << "Speed parser tests passed\n";
}
