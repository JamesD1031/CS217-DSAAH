public class Q3_1 {
    public static int n;
    public static long m;
    public static int[][] haybales;

    public static boolean check(int X) {
        long sum = 0;
        for (int r = 0; r < n; r++) {
            if (haybales[r][1] > X) {
                sum = 0;
                continue;
            }
            sum += haybales[r][0];
            if (sum >= m) return true;
        }
        return false;
    }

    public static void main(String[] args) {
        java.util.Scanner input = new java.util.Scanner(System.in);

        n = input.nextInt();
        m = input.nextLong();
        haybales = new int[n][2];

        int max = 0;

        for (int i = 0; i < n; i++) {
            haybales[i][0] = input.nextInt();
            haybales[i][1] = input.nextInt();
            if (haybales[i][1] > max) {
                max = haybales[i][1];
            }
        }

        int l = 0, r = max;
        while (l < r) {
            int mid = (l + r) / 2;
            if (check(mid)) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }
        System.out.println(l);
    }
}
