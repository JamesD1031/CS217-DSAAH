package Lab1;

import java.util.Scanner;

public class Q1_1 {
    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);
        int n;
        n = input.nextInt();
        int[] arr = new int[n];
        for (int i = 0; i < n; i++) {
            arr[i] = input.nextInt();
        }

        int key, i, j;
        for (i = 1; i < n; i++) {
            key = arr[i];
            for (j = i - 1; j >= 0; j--) {
                if (arr[j] > key) {
                    arr[j + 1] = arr[j];
                } else {
                    break;
                }
            }
            arr[j + 1] = key;
        }

        for (i = 0; i < n; i++) {
            System.out.print(arr[i] + " ");
        }
    }
}