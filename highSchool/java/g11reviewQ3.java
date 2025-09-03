
import java.util.Scanner;
import java.text.DecimalFormat;

public class g11reviewQ3 {
    public static void main(String [] args) {
        final float BURGER = 5.69f;
        final float FRIES = 3.49f;
        final float DRINK = 1.99f;
        final float PST = 0.08f;
        final float GST = 0.05f;
        float total = 0;
        Scanner input = new Scanner(System.in);
        DecimalFormat df2 = new DecimalFormat("0.00");

        System.out.print("How many burgers would you like? ");
        total += Integer.parseInt(input.nextLine())*BURGER;
        System.out.print("How many fries would you like? ");
        total += Integer.parseInt(input.nextLine())*FRIES;
        System.out.print("How many drinks would you like? ");
        total += Integer.parseInt(input.nextLine())*DRINK;
        System.out.println("Your subtotal is: $"+df2.format(total));
        System.out.println("Your PST is: $"+df2.format(total*PST));
        System.out.println("Your GST is: $"+df2.format(total*GST));
        System.out.println("Your total is $"+df2.format(total*(1+PST+GST)));
        System.out.print("Amount tendered: ");
        System.out.println("Change: $"+df2.format(Integer.parseInt(input.nextLine())-total*(1+PST+GST)));

    }
}