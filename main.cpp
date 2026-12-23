#include <iostream>
#include <stdexcept>
#include <utility>
#include "geo_coordinate_set.h"

int main() {
    const GeoCoordinate moscow(55.7558, 37.6173);
    const GeoCoordinate spb(59.9311, 30.3609);
    const GeoCoordinate tokyo(35.6762, 139.6503);
    const GeoCoordinate equator(0.0, 0.0);
    const GeoCoordinate sydney(-33.8688, 151.2093);

    GeoCoordinateSet route_a;
    route_a += moscow;
    route_a += spb;
    route_a += moscow;
    route_a += equator;

    GeoCoordinateSet route_b;
    route_b.add(tokyo);
    route_b.add(moscow);
    route_b.add(sydney);

    std::cout << "route_a (sorted, size=" << route_a.size() << "): " << route_a << '\n';
    std::cout << "route_b (sorted, size=" << route_b.size() << "): " << route_b << '\n';

    std::cout << "route_a(moscow) = " << std::boolalpha << route_a(moscow) << '\n';
    std::cout << "route_a.contains(tokyo) = " << route_a.contains(tokyo) << '\n';

    const GeoCoordinateSet both = route_a | route_b;
    const GeoCoordinateSet common = route_a & route_b;
    const GeoCoordinateSet only_a = route_a - route_b;

    std::cout << "route_a | route_b = " << both << '\n';
    std::cout << "route_a & route_b = " << common << '\n';
    std::cout << "route_a - route_b = " << only_a << '\n';
    std::cout << "common <= route_a: " << (common <= route_a) << '\n';
    std::cout << "route_a <= route_b: " << (route_a <= route_b) << '\n';

    GeoCoordinateSet copied(route_a);
    copied -= equator;
    std::cout << "copied after -= equator: " << copied << '\n';
    std::cout << "route_a unchanged: " << route_a << '\n';

    GeoCoordinateSet moved(std::move(copied));
    std::cout << "moved: " << moved << ", old copied empty: " << copied.empty() << '\n';

    try {
        const GeoCoordinate bad(95.0, 10.0);
        std::cout << bad << '\n';
    } catch (const std::invalid_argument& ex) {
        std::cout << "Validation caught: " << ex.what() << '\n';
    }

    return 0;
}
