import java.io.*;
import java.util.*;

public class Q6_2 {


    public static void main(String[] args) throws Exception {
        Reader in = new Reader();
        Writer out = new Writer();

        int T = in.nextInt();
        for (int k = 0; k < T; k++) {
            int n = in.nextInt();
            int[] arr = new int[n];
            for (int j = 0; j < n; j++) arr[j] = in.nextInt();
            long swaps = 0;
            if (n > 1) {
                int[] stack = new int[2*n];
                int sp = 0;
                stack[sp++] = 0;
                stack[sp++] = n - 1;

                while (sp > 0) {
                    int r = stack[--sp];
                    int l = stack[--sp];
                    if (l < r) {
                        int pivot = arr[(l + r) / 2];
                        int i = l - 1;
                        int j = r + 1;
                        while (true) {
                            while (i < r && arr[++i] < pivot) ;
                            while (j > l && arr[--j] > pivot) ;

                            if (i >= j) {
                                break;
                            }

                            int tmp = arr[i];
                            arr[i] = arr[j];
                            arr[j] = tmp;
                            swaps++;
                        }

                        int p = j;
                        int lSize = p - l + 1;
                        int rSize = r - p;
                        if (lSize < rSize) {
                            if (l < p) {
                                stack[sp++] = l;
                                stack[sp++] = p;
                            }
                            if (p + 1 < r) {
                                stack[sp++] = p + 1;
                                stack[sp++] = r;
                            }
                        } else {
                            if (p + 1 < r) {
                                stack[sp++] = p + 1;
                                stack[sp++] = r;
                            }
                            if (l < p) {
                                stack[sp++] = l;
                                stack[sp++] = p;
                            }
                        }
                    }
                }
                out.println(swaps);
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

