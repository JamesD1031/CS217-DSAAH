import java.util.*;
import java.io.*;

public class Q3_3 {
    public static int n, r, q;

    public static class Player implements Comparable<Player> {

        int id;
        int score;
        int power;

        Player(int id, int score, int power) {
            this.id = id;
            this.score = score;
            this.power = power;
        }

        @Override
        public int compareTo(Player other) {
            if (this.score != other.score) {
                return other.score - this.score;
            } else {
                return this.id - other.id;
            }
        }
    }

    public static void main(String[] args) throws IOException {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        BufferedWriter bw = new BufferedWriter(new OutputStreamWriter(System.out));

        StringTokenizer st = new StringTokenizer(br.readLine());
        n = Integer.parseInt(st.nextToken());
        r = Integer.parseInt(st.nextToken());
        q = Integer.parseInt(st.nextToken());

        Player[] players = new Player[2 * n];
        Player[] winners = new Player[n];
        Player[] losers = new Player[n];

        st = new StringTokenizer(br.readLine());
        for (int i = 0; i < 2 * n; i++) {
            players[i] = new Player(i + 1, Integer.parseInt(st.nextToken()), 0);
        }

        st = new StringTokenizer(br.readLine());
        for (int i = 0; i < 2 * n; i++) {
            players[i].power = Integer.parseInt(st.nextToken());
        }

        Arrays.sort(players);

        for (int i = 0; i < r; i++) {
            for (int j = 0; j < 2 * n; j += 2) {
                if (players[j].power > players[j + 1].power) {
                    players[j].score++;
                    winners[j / 2] = players[j];
                    losers[j / 2] = players[j + 1];
                } else {
                    players[j + 1].score++;
                    winners[j / 2] = players[j + 1];
                    losers[j / 2] = players[j];
                }
            }

            int w = 0, l = 0, k = 0;
            while (w < n && l < n) {
                if (winners[w].compareTo(losers[l]) <= 0) {
                    players[k++] = winners[w++];
                } else {
                    players[k++] = losers[l++];
                }
            }
            while (w < n) players[k++] = winners[w++];
            while (l < n) players[k++] = losers[l++];
        }

        bw.write(players[q - 1].id + "\n");
        bw.flush();
    }
}
