import java.io.*;
import java.util.*;

public class Q6_2pro {
    public static long swaps = 0;
    public static int[] arr;
    private static int length;
    private static int[] segMin;
    private static int[] segMax;


    private static void quickSort(int l, int r) {
        while(l<r){
            int q = partition(l, r);
            int lSize = q - l + 1;
            int rSize = r - q;
            if (lSize < rSize) {
                if(l<q) quickSort(l, q);
                l = q + 1;
            } else {
                if(q+1<r) quickSort(q + 1, r);
                r = q;
            }
        }
    }

    private static void build(int node, int l, int r) {
        if (l == r) {
            segMin[node] = segMax[node] = arr[l];
            return;
        }
        int mid = (l + r) >>> 1;
        int left = node << 1;
        int right = left | 1;
        build(left, l, mid);
        build(right, mid + 1, r);
        segMin[node] = Math.min(segMin[left], segMin[right]);
        segMax[node] = Math.max(segMax[left], segMax[right]);
    }

    private static void update(int node, int l, int r, int idx, int val) {
        if (l == r) {
            segMin[node] = segMax[node] = val;
            return;
        }
        int mid = (l + r) >>> 1;
        int left = node << 1;
        int right = left | 1;
        if (idx <= mid) {
            update(left, l, mid, idx, val);
        } else {
            update(right, mid + 1, r, idx, val);
        }
        segMin[node] = Math.min(segMin[left], segMin[right]);
        segMax[node] = Math.max(segMax[left], segMax[right]);
    }

    private static int findFirstGE(int node, int l, int r, int ql, int qr, int pivot) {
        if (ql > qr) return -1;
        if (ql > r || qr < l || segMax[node] < pivot) return -1;
        if (l == r) return l;
        int mid = (l + r) >>> 1;
        int left = node << 1;
        int right = left | 1;
        int pos = findFirstGE(left, l, mid, ql, qr, pivot);
        if (pos != -1) return pos;
        return findFirstGE(right, mid + 1, r, ql, qr, pivot);
    }

    private static int findLastLE(int node, int l, int r, int ql, int qr, int pivot) {
        if (ql > qr) return -1;
        if (ql > r || qr < l || segMin[node] > pivot) return -1;
        if (l == r) return l;
        int mid = (l + r) >>> 1;
        int left = node << 1;
        int right = left | 1;
        int pos = findLastLE(right, mid + 1, r, ql, qr, pivot);
        if (pos != -1) return pos;
        return findLastLE(left, l, mid, ql, qr, pivot);
    }


    private static int partition(int l, int r) {
        int pivot = arr[(l + r) >>> 1];
        int i = l - 1;
        int j = r + 1;
        while (true) {
            int nextI = findFirstGE(1, 0, length - 1, i + 1, r, pivot);
            if (nextI == -1) nextI = r + 1;
            i = nextI;

            int nextJ = findLastLE(1, 0, length - 1, l, j - 1, pivot);
            if (nextJ == -1) nextJ = l - 1;
            j = nextJ;

            if (i >= j) return j;

            int tmp = arr[i];
            arr[i] = arr[j];
            arr[j] = tmp;
            update(1, 0, length - 1, i, arr[i]);
            update(1, 0, length - 1, j, arr[j]);
            swaps++;
        }
    }

    public static void main(String[] args) throws Exception {
        Reader in = new Reader();
        Writer out = new Writer();

        int T = in.nextInt();
        for (int i = 0; i < T; i++) {
            int n = in.nextInt();
            arr = new int[n];
            for (int j = 0; j < n; j++) arr[j] = in.nextInt();
            swaps = 0;
            length = n;
            if (length > 0) {
                segMin = new int[length << 2];
                segMax = new int[length << 2];
                build(1, 0, length - 1);
                quickSort(0, n - 1);
            }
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

