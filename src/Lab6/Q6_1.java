import java.io.*;
import java.util.StringTokenizer;

public class Q6_1 {
    public static int n;
    public static int[] arr;

    public static void quickSortPro(int l, int r) {
        if (l < r) {
            int[] p = partitionPro(l, r);
            quickSortPro(l, p[0] - 1);
            quickSortPro(p[1] + 1, r);
        }
    }

    public static int[] partitionPro(int l, int r) {
        int pivot = arr[r];
        int lt = l, i = l, rt = r;
        while (i <= rt) {
            if (arr[i] < pivot) {
                int temp = arr[i];
                arr[i] = arr[lt];
                arr[lt] = temp;
                lt++;
                i++;
            } else if (arr[i] > pivot) {
                int temp = arr[i];
                arr[i] = arr[rt];
                arr[rt] = temp;
                rt--;
            } else {
                i++;
            }
        }
        return arr;
    }


    public static void quickSort(int l, int r) {
        if (l < r){
            int q = randomPartition(l,r);
            quickSort(l,q-1);
            quickSort(q+1,r);
        }
    }
    private static int randomPartition(int left, int right) {
        int pivotIndex = left + (int)(Math.random() * (right - left + 1));
        int tmp = arr[pivotIndex];
        arr[pivotIndex] = arr[right];
        arr[right] = tmp;
        int pivot = arr[right];
        int i = left - 1;
        for (int j = left; j < right; j++) {
            if (arr[j] <= pivot) {
                i++;
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
        int temp = arr[i + 1];
        arr[i + 1] = arr[right];
        arr[right] = temp;
        return i + 1;
    }

    public static void main(String[] args) throws Exception {
        Reader in = new Reader();
        Writer out = new Writer();

        n = in.nextInt();
        arr = new int[n];
        for (int i = 0; i < n; i++) {
            arr[i] = in.nextInt();
        }
        quickSort(0, n - 1);
        for (int i = 0; i < n; i++) {
            out.print(arr[i] + " ");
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

