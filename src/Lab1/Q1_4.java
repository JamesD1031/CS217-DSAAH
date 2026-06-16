package Lab1;

import java.util.Scanner;

public class Q1_4 {
    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);
        int n, q;
        n = input.nextInt();
        q = input.nextInt();
        String[] b_Code = new String[n];
        String[] d_Code = new String[q];
        for (int i = 0; i < n; i++) {
            b_Code[i] = input.next();
        }
        for (int i = 0; i < q; i++) {
            int num = input.nextInt();
            d_Code[i] = input.next();
        }

//        System.out.println("@");
        for (int i = 0; i < q; i++) {
            int cnt = 0;
            String[] temp = new String[n];
            for (int j = 0; j < n ; j++) {
                if (b_Code[j].endsWith(d_Code[i])) {
                    temp[cnt] = b_Code[j];
                    cnt++;
                }
            }
            if (cnt == 0) {
                System.out.println("-1");
            } else {
                for (int k = 0; k < cnt - 1; k++) {
                    for (int j = k+1; j < cnt; j++) {
                        if (Integer.parseInt(temp[k]) > Integer.parseInt(temp[j])) {
                            String t = temp[k];
                            temp[k] = temp[j];
                            temp[j] = t;
                        }
                    }
                }
                System.out.println(temp[0]);
            }
//            System.out.println("@");
//            sorting

        }
    }
}
