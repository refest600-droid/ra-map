#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>

struct Track {
    int id;
    double lon;
    double lat;
    double speed_kts;
};

double haversine_km(double lat1, double lon1, double lat2, double lon2) {
    constexpr double R = 6371.0;
    constexpr double PI = 3.14159265358979323846;
    double dlat = (lat2 - lat1) * PI / 180.0;
    double dlon = (lon2 - lon1) * PI / 180.0;
    double a = std::sin(dlat / 2.0) * std::sin(dlat / 2.0) +
               std::cos(lat1 * PI / 180.0) * std::cos(lat2 * PI / 180.0) *
               std::sin(dlon / 2.0) * std::sin(dlon / 2.0);
    return 2.0 * R * std::asin(std::sqrt(a));
}

int main() {
    std::vector<Track> tracks = {
        {101, 56.2, 26.5, 18.5},   // Strait of Hormuz
        {102, 103.8, 1.25, 21.0},  // Singapore Strait
        {103, 32.35, 30.0, 14.2},  // Suez Approach
        {104, -74.02, 40.68, 12.8} // NY Harbor
    };

    double ref_lat = 26.5, ref_lon = 56.2;
    std::cout << "RA-MAP C++ Geo Telemetry Engine\n";
    for (const auto& t : tracks) {
        double dist = haversine_km(ref_lat, ref_lon, t.lat, t.lon);
        std::cout << "Track #" << t.id
                  << " (" << std::fixed << std::setprecision(2) << t.lat << ", " << t.lon << ")"
                  << " speed=" << t.speed_kts << "kts"
                  << " dist_from_hormuz=" << std::setprecision(1) << dist << "km\n";
    }
    return 0;
}
