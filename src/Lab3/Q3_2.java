
import java.util.List;
import java.util.Scanner;
import java.util.ArrayList;

public class Q3_2 {
    public static List<String> ops = new ArrayList<>();
    public static int[] cur;

    public static void op1(int v) {

        if (v < 0 || v > n) return;

        ops.add("1 " + v);
        for (int i = 0; i < n; i++) {
            if (cur[i] == v) {
                cur[i]++;
            }
        }
    }

    public static void op2(int i) {

        ops.add("2 " + (i + 1));
        cur[i]++;
    }

    public static void operate(List<Integer> idx, int l, int r) {
        if (idx.isEmpty()) return;

        if (l == r) {
            for (int i : idx) if (cur[i] < l) op2(i);
            return;
        }


        int mid = (l + r) / 2;
        List<Integer> low = new ArrayList<>();
        List<Integer> high = new ArrayList<>();

        for (int i : idx) {
            if (b[i] <= mid) low.add(i);
            else high.add(i);
        }

        for (int i : high) {
            if (cur[i] < l) op2(i);
        }

        for (int j = l; j < mid; j++) {
            for (int i : high) while (cur[i] < j) op2(i);
            op1(j);
        }

        operate(low, l, mid);
        operate(high, mid + 1, r);

    }

    public static int n;
    public static int[] b;

    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);

        n = input.nextInt();
        b = new int[n];
        cur = new int[n];

        int max = 0;
        for (int i = 0; i < n; i++) {
            b[i] = input.nextInt();
            max = Math.max(max, b[i]);
        }

        List<Integer> idx = new ArrayList<>();

        for (int i = 0; i < n; i++) {
            if (b[i] >= 1) idx.add(i);
        }

        if (max >= 1) operate(idx, 1, max);

        System.out.println(ops.size());
        for (String s : ops) System.out.println(s);
    }
}
