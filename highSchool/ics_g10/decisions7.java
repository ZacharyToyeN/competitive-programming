import java.util.Scanner;

public class decisions7{
    public static void main(String args[]){
        Scanner console = new Scanner(System.in);
        int largestSoFar = 0;
        int number = 0;

        System.out.print("Number: ");
        largestSoFar = console.nextInt();

        for (int counter = 2; counter <= 10; counter += 1) {
            System.out.println("Number: ");
            number = console.nextInt();

            if (number > largestSoFar) {
                largestSoFar = number;
            }
        }
        System.out.println(largestSoFar);
    }
}