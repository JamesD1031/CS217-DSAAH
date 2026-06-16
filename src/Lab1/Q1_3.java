package Lab1;

import java.util.Scanner;

public class Q1_3 {
    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);
        int n, m;
        n = input.nextInt();
        m = input.nextInt();
        int[][] arr = new int[n][2];
        for (int i = 0; i < n; i++) {
            arr[i][0] = input.nextInt();
            arr[i][1] = input.nextInt();
        }

        int biggest;
        for (int i = 0; i < n - 1; i++) {
            biggest = i;
            for (int j = i + 1; j < n; j++) {
                if (arr[j][1] > arr[biggest][1] || arr[j][1] >= arr[biggest][1] && arr[j][0] < arr[biggest][0]) {
                    biggest = j;
                }
            }
            if (biggest != i) {
                int[] temp = arr[i];
                arr[i] = arr[biggest];
                arr[biggest] = temp;
            }
        }

        int k = (int) (m * 1.5);
        int cutoff = arr[k - 1][1];

        int sum = 0;
        for (int i = 0; i < n; i++) {
            if (arr[i][1] >= cutoff) {
//                System.out.println("@");
                sum++;
            } else break;
        }

        System.out.println(cutoff + " " + sum);
        for (int i = 0; i < sum; i++) {
            System.out.println(arr[i][0] + " " + arr[i][1]);
        }
    }
}
