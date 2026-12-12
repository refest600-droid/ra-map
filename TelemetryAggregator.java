import java.util.ArrayList;
import java.util.List;

public class TelemetryAggregator {
    static class FeedNode {
        final String layer;
        final String label;
        final double lat;
        final double lon;
        final boolean active;

        FeedNode(String layer, String label, double lat, double lon, boolean active) {
            this.layer = layer;
            this.label = label;
            this.lat = lat;
            this.lon = lon;
            this.active = active;
        }
    }

    public static void main(String[] args) {
        List<FeedNode> nodes = new ArrayList<>();
        nodes.add(new FeedNode("maritime", "Strait of Hormuz Digest", 26.5, 56.2, true));
        nodes.add(new FeedNode("earthquakes", "USGS Seismic Monitor", 38.1, 142.3, true));
        nodes.add(new FeedNode("satellites", "CelesTrak LEO Track", 41.0, 29.0, true));
        nodes.add(new FeedNode("cctv", "Bosphorus Cam #01", 41.01, 28.98, true));

        long activeCount = nodes.stream().filter(n -> n.active).count();
        System.out.println("RA-MAP Java Telemetry Aggregator: " + activeCount + "/" + nodes.size() + " nodes active");
        for (FeedNode n : nodes) {
            if (n.active) {
                System.out.printf("  [%s] %s @ (%.2f, %.2f)%n", n.layer, n.label, n.lat, n.lon);
            }
        }
    }
}
