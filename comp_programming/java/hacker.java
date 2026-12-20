import java.io.*;
import java.math.*;
import java.security.*;
import java.text.*;
import java.util.*;
import java.util.concurrent.*;
import java.util.regex.*;

public class hacker {
    public static void main(String[] args) {
        int n = 213;
        int pow2 = (int)Math.pow(2, 30);
        int i = 30;
        List<Integer> ans = new ArrayList<Integer>();
        while(i >= 0) {
            if(n % pow2 == 0) {
                System.out.println("hi" + i);
                ans.add(0, i);
                n -= pow2;
            }
            i -= 1;
            pow2 /= 2;
        }
        ans.add(0, ans.size());
        System.out.println(ans);
    }
}