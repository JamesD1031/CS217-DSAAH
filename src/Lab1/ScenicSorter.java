import java.io.*;
import java.util.*;

public class ScenicSorter {
  static class FastScanner {
    private final BufferedInputStream in = new BufferedInputStream(System.in);
    private final byte[] buffer = new byte[1 << 16];
    private int ptr = 0, len = 0;

    private int read() throws IOException {
      if (ptr >= len) {
        len = in.read(buffer);
        ptr = 0;
        if (len <= 0) return -1;
      }
      return buffer[ptr++];
    }

    String next() throws IOException {
      StringBuilder sb = new StringBuilder();
      int c;
      do {
        c = read();
      } while (c <= ' ' && c != -1);
      while (c > ' ') {
        sb.append((char)c);
        c = read();
      }
      return sb.toString();
    }

    int nextInt() throws IOException {
      return Integer.parseInt(next());
    }
  }

  static class Spot {
    String id;
    int rating, distance, cost, duration;

    Spot(String id, int rating, int distance, int cost, int duration) {
      this.id = id;
      this.rating = rating;
      this.distance = distance;
      this.cost = cost;
      this.duration = duration;
    }
  }

  static int cmp(Spot a, Spot b) {
    if (a.rating != b.rating) return Integer.compare(b.rating, a.rating);
    if (a.distance != b.distance) return Integer.compare(a.distance, b.distance);
    if (a.cost != b.cost) return Integer.compare(a.cost, b.cost);
    return a.id.compareTo(b.id);
  }

  static List<String> chooseSpots(List<Spot> spots, int k, int maxCost, int maxDuration) {
    List<String> ans = new ArrayList<>();
    if (k <= 0) return ans;

    for (Spot s : spots) {
      if (s.cost > maxCost || s.duration > maxDuration)
        continue;
      ans.add(s.id);
      if (ans.size() == k) break;
    }
    return ans;
  }

  public static void main(String[] args) throws Exception {
    FastScanner fs = new FastScanner();
    int n = fs.nextInt();
    int q = fs.nextInt();

    List<Spot> spots = new ArrayList<>();
    for (int i = 0; i < n; i++) {
      String id = fs.next();
      int rating = fs.nextInt();
      int distance = fs.nextInt();
      int cost = fs.nextInt();
      int duration = fs.nextInt();
      spots.add(new Spot(id, rating, distance, cost, duration));
    }
    spots.sort(ScenicSorter::cmp);

    StringBuilder out = new StringBuilder();
    for (int i = 0; i < q; i++) {
      int k = fs.nextInt();
      int maxCost = fs.nextInt();
      int maxDuration = fs.nextInt();
      List<String> ans = chooseSpots(spots, k, maxCost, maxDuration);
      out.append(ans.isEmpty() ? "NONE" : String.join(" ", ans));
      if (i + 1 < q) out.append('\n');
    }
    System.out.print(out);
  }
}
