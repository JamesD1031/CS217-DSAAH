import java.io.*;
import java.util.*;

public class Q4_1 {
    public static void main(String[] args) throws Exception {
        Reader in = new Reader();
        Writer out = new Writer();
        int T = in.nextInt();

        while (T-- > 0) {
            int n = in.nextInt();
            int[] v = new int[n + 1];
            for (int i = 1; i <= n; i++) v[i] = in.nextInt();

            int[] heap = new int[n + 2];
            for (int i = 1; i <= n; i++) heap[i] = in.nextInt();

            int[] op = new int[n + 1];
            boolean possible = true;
            int size = n;
            int[] path = new int[64];

            for (int i = n; i >= 1 && possible; i--) {
                int value = v[i];
                int pathLen = 0;
                int cur = i;
                while (cur > 0) {
                    path[pathLen++] = cur;
                    cur >>= 1;
                }

                int idx = -1;
                for (int t = 0; t < pathLen; t++) {
                    int node = path[t];
                    if (node <= size && heap[node] == value) {
                        idx = t;
                        break;
                    }
                }
                if (idx == -1) {
                    possible = false;
                    break;
                }

                int bit;
                if (idx > 0) {
                    int childValue = heap[path[idx - 1]];
                    if (value > childValue) {
                        bit = 1;
                    } else if (value < childValue) {
                        bit = 0;
                    } else {
                        possible = false;
                        break;
                    }
                    for (int t = idx - 1; t >= 0; t--) {
                        int childVal = heap[path[t]];
                        if (bit == 0) {
                            if (value >= childVal) {
                                possible = false;
                                break;
                            }
                        } else {
                            if (value <= childVal) {
                                possible = false;
                                break;
                            }
                        }
                    }
                    if (!possible) break;
                } else {
                    int parentIdx = (pathLen > 1 && path[1] <= size) ? path[1] : -1;
                    boolean canMin = parentIdx == -1 || heap[parentIdx] <= value;
                    boolean canMax = parentIdx == -1 || heap[parentIdx] >= value;
                    if (!canMin && !canMax) {
                        possible = false;
                        break;
                    }
                    bit = canMin ? 0 : 1;
                }

                if (idx + 1 < pathLen) {
                    int parentIdx = path[idx + 1];
                    if (parentIdx <= size) {
                        int parentVal = heap[parentIdx];
                        if (bit == 0 && parentVal > value) {
                            possible = false;
                            break;
                        }
                        if (bit == 1 && parentVal < value) {
                            possible = false;
                            break;
                        }
                    }
                }

                op[i] = bit;

                for (int t = idx; t >= 1; t--) {
                    int parentIdx = path[t];
                    int childIdx = path[t - 1];
                    int temp = heap[parentIdx];
                    heap[parentIdx] = heap[childIdx];
                    heap[childIdx] = temp;
                }

                size--;
            }

            if (!possible) {
                out.println("Impossible");
            } else {
                StringBuilder sb = new StringBuilder();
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

