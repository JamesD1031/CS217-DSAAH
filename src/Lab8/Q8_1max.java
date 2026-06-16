import java.io.*;
import java.util.Arrays;
import java.util.StringTokenizer;

public class Q8_1max {
    public static void main(String[] args) throws Exception {
        Reader in = new Reader();
        Writer out = new Writer();

        int n = in.nextInt();
        int[] a = new int[n + 1];
        for (int i = 1; i <= n; i++) a[i] = in.nextInt();

        long[] pair = new long[n];
        for (int i = 1; i <= n; i++) {
            long hi = ((long) a[i]) << 32;
            long lo = (long) i & 0xffffffffL;
            pair[i - 1] = hi | lo;
        }
        Arrays.sort(pair);

        int[] order = new int[n];
        for (int i = 0; i < n; i++) order[i] = (int) (pair[i] & 0xffffffffL);

        int[] prev = new int[n];
        int[] next = new int[n];
        for (int i = 0; i < n; i++) {
            prev[i] = i - 1;
            next[i] = i + 1;
        }
        if (n > 0) next[n - 1] = -1;

        int[] pos = new int[n + 1];
        for (int i = 0; i < n; i++) pos[order[i]] = i;

        int[] ansD = new int[n + 1];
        int[] ansJ = new int[n + 1];

        for (int i = n; i >= 2; i--) {
            int p = pos[i];
            int l = prev[p];
            int r = next[p];

            int bestJ = -1;
            int bestD = Integer.MAX_VALUE;

            if (l != -1) {
                int j = order[l];
                int d = Math.abs(a[i] - a[j]);
                if (d < bestD || (d == bestD && j < bestJ)) {
                    bestD = d;
                    bestJ = j;
                }
            }
            if (r != -1) {
                int j = order[r];
                int d = Math.abs(a[i] - a[j]);
                if (d < bestD || (d == bestD && j < bestJ)) {
                    bestD = d;
                    bestJ = j;
                }
            }

            ansD[i] = bestD;
            ansJ[i] = bestJ;

            if (l != -1) next[l] = r;
            if (r != -1) prev[r] = l;
        }

        for (int i = 2; i <= n; i++) {
            out.print(ansD[i]);
            out.print(" ");
            out.println(ansJ[i]);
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
            try {
                while (!this.tokenizer.hasMoreTokens()) {
                    String nextLine = this.innerNextLine();
                    if (nextLine == null) return false;
                    this.tokenizer = new StringTokenizer(nextLine);
                }
            } catch (Exception e) {
                return false;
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
