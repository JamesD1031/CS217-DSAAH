import java.io.*;
import java.util.StringTokenizer;

public class Q8_1 {
    public static class Node {
        int value;
        Node left;
        Node right;
        int index;
        int priority;

        Node(int v, int idx) {
            this.value = v;
            this.index = idx;
        }
    }

    public static class BST {
        Node root;
        final java.util.Random rand = new java.util.Random();

        static class Neighbors {
            Node pred;
            Node succ;

            Neighbors(Node p, Node s) {
                this.pred = p;
                this.succ = s;
            }
        }

        public Node rLeft(Node x){
            Node y = x.right;
            x.right = y.left;
            y.left = x;
            return y;
        }

        public Node rRight(Node y){
            Node x = y.left;
            y.left = x.right;
            x.right = y;
            return x;
        }

        public Node update(Node cur, Node node, Neighbors nb) {
            if(cur == null) return node;
            if(node.value < cur.value){
                nb.succ = cur;
                cur.left = update(cur.left,node,nb);
                if(cur.left.priority < cur.priority) cur = rRight(cur);
            } else {
                nb.pred = cur;
                cur.right = update(cur.right,node,nb);
                if(cur.right.priority < cur.priority) cur = rLeft(cur);
            }
            return cur;
        }

        Neighbors update(int value, int index) {
            Neighbors nb = new Neighbors(null, null);
            Node node = new Node(value, index);
            node.priority = rand.nextInt();
            root = update(root, node, nb);
            return nb;
        }
    }


    public static void main(String[] args) throws Exception {
        Reader in = new Reader();
        Writer out = new Writer();
        int n = in.nextInt();
        int[] arr = new int[n + 1];
        for (int i = 1; i <= n; i++) {
            arr[i] = in.nextInt();
        }

        BST bst = new BST();

        int a1 = arr[1];
        bst.update(a1, 1);

        for (int i = 2; i <= n; i++) {
            int x = arr[i];
            BST.Neighbors nb = bst.update(x, i);
            if (nb.pred != null && nb.succ != null) {
                int d1 = Math.abs(nb.pred.value - x);
                int d2 = Math.abs(nb.succ.value - x);
                if (d1 < d2 || (d1 == d2 && nb.pred.index < nb.succ.index)) {
                    out.print(d1 + " ");
                    out.println(nb.pred.index);
                } else {
                    out.print(d2 + " ");
                    out.println(nb.succ.index);
                }
            } else if (nb.pred != null) {
                out.print(Math.abs(nb.pred.value - x) + " ");
                out.println(nb.pred.index);
            } else if (nb.succ != null) {
                out.print(Math.abs(nb.succ.value - x) + " ");
                out.println(nb.succ.index);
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
