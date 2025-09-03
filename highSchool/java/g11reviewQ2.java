// package java;
import java.util.Scanner;

public class g11reviewQ2 {
    public static void main(String [] args) {
        Scanner input = new Scanner(System.in);
        float total = 0;
        for (int i = 0; i < 3; i++) {
            System.out.print("Enter a number: ");
            total += input.nextFloat();
        }
        System.out.println("The average is " + total / 3.0);

    }
}