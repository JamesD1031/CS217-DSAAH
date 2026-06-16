// java

import java.io.*;
import java.util.*;

public class Q6_2max {
    public static long swaps = 0;
    public static int[] arr;
    public static int[] Lidx;
    public static int[] Ridx;

    public static void quickSortPro(int l0, int r0) {
        ArrayDeque<int[]> st = new ArrayDeque<>();
        st.push(new int[]{l0, r0});
        while (!st.isEmpty()) {
            int[] seg = st.pop();
            int l = seg[0], r = seg[1];
            if (l >= r) continue;
            int p = partition_fast(l, r);
            if (p - l > r - (p + 1)) {
                if (l < p) st.push(new int[]{l, p});
                if (p + 1 < r) st.push(new int[]{p + 1, r});
            } else {
                if (p + 1 < r) st.push(new int[]{p + 1, r});
                if (l < p) st.push(new int[]{l, p});
            }
        }
    }

    public static int partition_fast(int l, int r) {
        int mid = (l + r) >>> 1;
        int pivot = arr[mid];
        int cntLess = 0;
        for (int i = l; i <= r; i++) if (arr[i] < pivot) cntLess++;
        int rs = 0, ls = 0;
        for (int i = l; i < mid; i++) if (arr[i] > pivot) Ridx[rs++] = i;
        for (int j = r; j > mid; j--) if (arr[j] < pivot) Lidx[ls++] = j;
        int pairs = Math.min(rs, ls);
        for (int t = 0; t < pairs; t++) {
            int x = Ridx[t], y = Lidx[t];
            if (x >= y) {
                pairs = t;
                break;
            }
            int tmp = arr[x];
            arr[x] = arr[y];
            arr[y] = tmp;
            swaps++;
        }
        int p = l + cntLess - 1;
        if (pairs == 0 && (cntLess == 0 || cntLess == r - l + 1)) {
            p = (cntLess == 0) ? (mid - 1) : mid;
        }
        return p;
    }

    public static void main(String[] args) throws Exception {
        Reader in = new Reader();
        Writer out = new Writer();
        int T = in.nextInt();
        for (int i = 0; i < T; i++) {
            int n = in.nextInt();
            arr = new int[n];
            for (int j = 0; j < n; j++) arr[j] = in.nextInt();
            Lidx = new int[n];
            Ridx = new int[n];
            swaps = 0;
            quickSortPro(0, n - 1);
            out.println(swaps);
        }
        out.close();
    }

    static class Reader {
        private BufferedReader reader;
        private StringTokenizer tokenizer;

        public Reader(String filePath) {
            try {
                this.reader = new BufferedReader(new FileReader(filePath));
                this.tokenizer = new StringTokenizer("");
            } catch (FileNotFoundException e) {
                throw new RuntimeException("file named " + filePath + " not found");
            }
        }

        public Reader() {
            this.reader = new BufferedReader(new InputStreamReader(System.in));
            this.tokenizer = new StringTokenizer("");
        }

        private String innerNextLine() {
            try {
                return this.reader.readLine();
            } catch (IOException e) {
                return null;
            }
        }

        public boolean hasNext() {
            while (!this.tokenizer.hasMoreTokens()) {
                String nextLine = this.innerNextLine();
                if (nextLine == null) return false;
                this.tokenizer = new StringTokenizer(nextLine);
            }
            return true;
        }

        public String nextLine() {
            this.tokenizer = new StringTokenizer("");
            return this.innerNextLine();
        }

        public String next() {
            this.hasNext();
            return this.tokenizer.nextToken();
        }

        public int nextInt() {
            return Integer.parseInt(this.next());
        }

        public long nextLong() {
            return Long.parseLong(this.next());
        }

        public double nextDouble() {
            return Double.parseDouble(this.next());
        }
    }

    static class Writer implements Closeable {
        private BufferedWriter writer;

        public Writer(String filepath) {
            try {
                writer = new BufferedWriter(new FileWriter(filepath));
            } catch (IOException e) {
                throw new RuntimeException("cannot write file <" + filepath + ">");
            }
        }

        public Writer() {
            writer = new BufferedWriter(new OutputStreamWriter(System.out));
        }

        public void print(Object object) {
            try {
                writer.write(object.toString());
            } catch (IOException ignored) {
            }
        }

        public void println(Object object) {
            try {
                writer.write(object.toString());
                writer.newLine();
            } catch (IOException ignored) {
            }
        }

        public void printlnAndFlush(Object object) {
            try {
                writer.write(object.toString());
                writer.newLine();
                writer.flush();
            } catch (IOException ignored) {
            }
        }

        @Override
        public void close() {
            try {
                writer.flush();
                writer.close();
            } catch (IOException ignored) {
            }
        }
    }
}
