import java.util.StringTokenizer;
import java.io.*;

public class Q2_1 {
    static final long MOD = 1000000007;
    public static void main(String[] args) throws IOException {
        FastReader input = new FastReader();
        int n = input.nextInt();
        int p = input.nextInt();
        int m = input.nextInt();
        int[][] mat1 = new int[n][p];
        int[][] mat2 = new int[p][m];
        long[][] result = new long[n][m];



        for (int i = 0; i < n; i++)
            for (int j = 0; j < p; j++)
                mat1[i][j] = (int)(((input.nextInt() % MOD) + MOD) % MOD);

        for (int i = 0; i < p; i++)
            for (int j = 0; j < m; j++)
                mat2[i][j] = (int)(((input.nextInt() % MOD) + MOD) % MOD);


        for (int i = 0; i < n; i++) {
            for (int j = 0; j < p; j++) {
                long a = mat1[i][j];
                if(a == 0) continue;
                for (int k = 0; k < m; k++) {
                    result[i][k] += (mat2[j][k] * a) % MOD;
                    if(result[i][k] >= (1L<<60)) result[i][k] %= MOD;
                }
            }
        }

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                System.out.print(result[i][j]%MOD + " ");
            }
            System.out.println();
        }
    }

//快读类
    static class FastReader {
        BufferedReader br;
        StringTokenizer st;

        FastReader() {
            br = new BufferedReader(new InputStreamReader(System.in));
        }

        String next() throws IOException {
            while (st == null || !st.hasMoreElements()) {
                st = new StringTokenizer(br.readLine());
            }
            return st.nextToken();
        }

        int nextInt() throws IOException {
            return Integer.parseInt(next());
        }
    }
}
