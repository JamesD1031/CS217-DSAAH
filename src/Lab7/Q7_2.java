package Lab7;

import java.io.*;
import java.util.StringTokenizer;

public class Q7_2 {
    public static int digitAt(String s, int digitIndex){
        int pos = s.length() - 1 - digitIndex;
        if(pos<0) return 0;
        char ch = s.charAt(pos);
        return ch - '0';
    }

    public static void main(String[] args) throws Exception {
        Reader in = new Reader();
        Writer out = new Writer();
        int n = in.nextInt();
        int[][] a= new int[n][];
        int maxLen = 0;
        for (int i = 0; i < n; i++) {
            String s = in.nextLine();
            a[i] = new int[s.length()];
            if(s.length() > maxLen) {
                maxLen = s.length();
            }
            for (int j = 0; j < s.length(); j++) {
                a[i][j] = s.charAt(j) - '0';
            }
        }

        int[][] b = new int[n][];
        for(int i = maxLen-1;i>=0;i--){
            int[] count = new int[12];
            for (int j = 0; j < n; j++) {
                int key = (i < a[j].length) ? (a[j][i] + 1) : 0;
                count[key + 1]++;
            }
            for (int j = 0; j < 11; j++) {
                count[j + 1] += count[j];
            }
            for (int j = 0; j < n; j++) {
                int key = (i < a[j].length) ? (a[j][i] + 1) : 0;
                b[count[key]] = a[j];
                count[key]++;
            }
            int[][] temp = a;
            a = b;
            b = temp;
        }

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < a[i].length; j++) {
                out.print(a[i][j]);
            }
            out.println("");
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

