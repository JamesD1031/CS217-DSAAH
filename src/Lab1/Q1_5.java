package Lab1;

import java.util.Scanner;

class Team {
    String name;
    int score = 0;
    int index;
}


public class Q1_5 {
    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);
        int N;
        N = input.nextInt();
        Team[] teams = new Team[N];
//        io
        for (int i = 0; i < N; i++) {
            int[] Eij = new int[6];
            int Pi;
            teams[i] = new Team();
            teams[i].name = input.next();
            Pi = input.nextInt();
            for (int j = 0; j < 6; j++) {
                Eij[j] = input.nextInt();
            }
            for (int j = 0; j < 6; j++) {
                for (int k = j + 1; k < 6; k++) {
                    if (Eij[j] < Eij[k]) {
                        int t = Eij[j];
                        Eij[j] = Eij[k];
                        Eij[k] = t;
                    }
                }
            }
            for (int j = 1; j < 5; j++) {
                teams[i].score += Eij[j];
            }
            teams[i].score += Pi * 10;
            teams[i].index = i;
        }


        for (int i = 0; i < N - 1; i++) {
            int max = i;
//            sorting
            for (int j = i + 1; j < N; j++) {
                if (teams[j].score > teams[max].score || (teams[j].score == teams[max].score && teams[j].index < teams[max].index)) {
                    max = j;
                }
            }
            if(max != i){
                Team t = teams[i];
                teams[i] = teams[max];
                teams[max] = t;
            }
        }

        int cutoff = teams[Math.min(N, 3) - 1].score, cnt = 0, pre = -1;

        int sum = 0;
        for (int j = 0; j < N && sum < 100; j++) {
            if (teams[j].score >= cutoff) {
                System.out.println(teams[j].name + " " + teams[j].score);
                sum++;
            } else break;
        }

    }
}
