import java.io.*;
import java.util.*;

public class Q4_1pro {
    public static void main(String[] args) throws Exception {
        Reader in = new Reader();
        Writer out = new Writer();
        int T = in.nextInt();

        while (T-- > 0) {
            int n = in.nextInt();
            int[] v = new int[n + 1];
            int[] heap = new int[n + 1];

            for (int i = 1; i <= n; i++) v[i] = in.nextInt();
            for (int i = 1; i <= n; i++) heap[i] = in.nextInt();

            char[] op = new char[n + 1];
            boolean okAll = true;

            int[] path = new int[32];
            int[] backup = new int[32];
            int[] oldPath = new int[32];
            int[] thPath = new int[32];
            int[] cand = new int[32];

            for (int k = n; k >= 1; k--) {
                int x = v[k];
                if (k == 1) {
                    if (heap[1] != x) {
                        okAll = false;
                    } else {
                        op[1] = '0';
                    }
                    break;
                }

                int len = 0;
                int t = k;
                while (t >= 1) {
                    path[len++] = t;
                    t >>= 1;
                }

                for (int i = 0, j = len - 1; i < j; i++, j--) {
                    int tmp = path[i];
                    path[i] = path[j];
                    path[j] = tmp;
                }


                for (int i = 0; i < len; i++) backup[i] = heap[path[i]];

                int candCount = 0;
                for (int i = 0; i < len; i++) {
                    if (backup[i] == x) cand[candCount++] = i;
                }
                if (candCount == 0) {
                    okAll = false;
                    break;
                }

                boolean found = false;

                for (int ci = candCount - 1; ci >= 0 && !found; ci--) {
                    int idx = cand[ci];


                    int l1 = len - 1;
                    for (int j = 0; j < l1; j++) {
                        oldPath[j] = (j < idx) ? backup[j] : backup[j + 1];
                    }


                    for (int choose = 0; choose <= 1 && !found; choose++) {

                        for (int j = 0; j < l1; j++) thPath[j] = oldPath[j];
                        thPath[l1] = x;

                        int pos = l1;
                        if (choose == 0) {

                            while (pos > 0) {
                                int par = pos - 1;
                                if (thPath[par] <= thPath[pos]) break;
                                int tmp = thPath[par];
                                thPath[par] = thPath[pos];
                                thPath[pos] = tmp;
                                pos = par;
                            }
                        } else {

                            while (pos > 0) {
                                int par = pos - 1;
                                if (thPath[par] >= thPath[pos]) break;
                                int tmp = thPath[par];
                                thPath[par] = thPath[pos];
                                thPath[pos] = tmp;
                                pos = par;
                            }
                        }


                        int j = 0;
                        for (; j < len; j++) {
                            if (thPath[j] != backup[j]) break;
                        }
                        if (j == len) {

                            op[k] = (char) ('0' + choose);
                            for (int p = 0; p < l1; p++) heap[path[p]] = oldPath[p];
                            found = true;
                            break;
                        }
                    }
                }

                if (!found) {
                    okAll = false;
                    break;
                }
            }

            if (!okAll) {
                out.println("Impossible");
            } else {
                StringBuilder sb = new StringBuilder(n);
                for (int i = 1; i <= n; i++) sb.append(op[i]);
                out.println(sb.toString());
            }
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
