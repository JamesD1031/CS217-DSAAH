import java.io.*;
import java.util.ArrayList;
import java.util.PriorityQueue;
import java.util.StringTokenizer;

public class Q4_2 {
    public static void main(String[] args) throws Exception {
        Reader in = new Reader();
        Writer out = new Writer();
        int n = in.nextInt();
        PriorityQueue<Integer> heap = new PriorityQueue<>();
        ArrayList<String> list = new ArrayList<>();

        while (n-- > 0) {
            String op;
            int num;

            switch (op = in.next()) {
                case "insert":
                    num = in.nextInt();
                    list.add("insert " + num);
                    heap.add(num);
                    break;
                case "removeMin":
                    if (heap.isEmpty()) {
                        heap.add(0);
                        list.add("insert 0");
                    }
                    heap.poll();
                    list.add("removeMin");
                    break;
                case "getMin":
                    num = in.nextInt();
                    while (!heap.isEmpty() && heap.peek() < num) {
                        heap.poll();
                        list.add("removeMin");
                    }
                    if (heap.isEmpty() || heap.peek() > num) {
                        heap.add(num);
                        list.add("insert " + num);
                    }
                    list.add("getMin " + num);
                    break;
            }
        }

        out.println(list.size());
        for(int i = 0; i < list.size(); i++){
            out.println(list.get(i));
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

