import java.io.*;
import java.util.StringTokenizer;


public class Reader {
    private BufferedReader reader;
    private StringTokenizer tokenizer;
    private String filePath = "test.txt";

    public Reader(String filePath) {
        this.filePath = filePath;
        try {
            this.reader = new BufferedReader(new FileReader(filePath));
            this.tokenizer = new StringTokenizer("");
        }catch (FileNotFoundException e){
            System.out.printf("file named %s not found\n",filePath);
        }
    }
    public Reader(){
        try {
            this.reader = new BufferedReader(new InputStreamReader(System.in));
            this.tokenizer = new StringTokenizer("");
        }catch (Exception e){
            System.out.println(e.toString());
        }
    }

    private String innerNextLine() {
        try {
            return this.reader.readLine();
        } catch (IOException var2) {
            return null;
        }
    }

    public boolean hasNext() {
        while(!this.tokenizer.hasMoreTokens()) {
            String nextLine = this.innerNextLine();
            if (nextLine == null) {
                return false;
            }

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

    public double nextDouble(){
        return Double.parseDouble(this.next());
    }

    public long nextLong() {
        return Long.parseLong(this.next());
    }
}
