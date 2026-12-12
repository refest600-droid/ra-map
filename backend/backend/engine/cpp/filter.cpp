#include <iostream>
#include <vector>

struct TrackPoint {
    double lon;
    double lat;
    double value;
};

int main() {
    std::vector<TrackPoint> tracks = {
        {56.2, 26.5, 18.4},
        {103.8, 1.25, 22.0},
        {-74.0, 40.7, 9.5}
    };

    double min_lon = -180.0, max_lon = 180.0;
    double min_lat = -85.0, max_lat = 85.0;
    double min_val = 15.0;

    size_t matched = 0;
    for (const auto& pt : tracks) {
        if (pt.lon >= min_lon && pt.lon <= max_lon &&
            pt.lat >= min_lat && pt.lat <= max_lat &&
            pt.value >= min_val) {
            ++matched;
        }
    }

    std::cout << "Matched telemetry points: " << matched << "/" << tracks.size() << "\n";
    return 0;
}
