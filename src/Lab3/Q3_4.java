import java.util.Scanner;

public class Q3_4 {
    public static int n;
    public static int[] arr;

    public static long count(int arr[], int l, int r) {
        if (l >= r) return 0;
        int mid = (l + r) / 2;
        long count = 0;
        count += count(arr, l, mid);
        count += count(arr, mid + 1, r);
        count += merge(arr, l, mid, r);
        return count;
    }

    public static long merge(int arr[], int l, int m, int r) {
        int i = l, j = m + 1, k = 0;
        /*int n1 = m - l + 1;
        int n2 = r - m;*/
        int[] temp = new int[r - l + 1];
        long cnt = 0;
        while (i <= m && j <= r) {
            if (arr[i] <= arr[j]) {
                temp[k++] = arr[i++];
            } else {
                temp[k++] = arr[j++];
                cnt += (m + 1 - i);
            }
        }

        while (i <= m) {
            temp[k++] = arr[i++];
        }
        while (j <= r) {
            temp[k++] = arr[j++];
        }
        System.arraycopy(temp, 0, arr, l, temp.length);
        return cnt;
    }

    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);
        n = input.nextInt();
        arr = new int[n];

        for (int i = 0; i < n; i++) {
            arr[i] = input.nextInt();
        }

        System.out.println(count(arr, 0, n - 1));
    }
}

