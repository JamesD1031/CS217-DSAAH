import java.io.*;


public class Writer implements Closeable {
    private String filePath = "out.txt";
    private BufferedWriter writer;
    public Writer(String filepath){
        this.filePath = filepath;
        try{
            writer = new BufferedWriter(new FileWriter(filepath));
        }
        catch (IOException e){
            throw new RuntimeException("cannot write file <" + filepath + ">");
        }
    }
    public Writer(){
        writer = new BufferedWriter(new OutputStreamWriter(System.out));
    }
//    private BufferedWriter writer = new BufferedWriter(new OutputStreamWriter(System.out));

    public void print(Object object) {
        try {
            writer.write(object.toString());
        } catch (IOException e) {
            return;
        }
    }

    public void println(Object object) {
        try {
            writer.write(object.toString());
            writer.write("\n");
        } catch (IOException e) {
            return;
        }
    }

    @Override
    public void close() {
        try {
            writer.close();
        } catch (IOException e) {
            return;
        }
    }
}
