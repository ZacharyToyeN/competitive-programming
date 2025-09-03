import java.util.ArrayList;
import java.util.Scanner;
import java.net.*;
import java.io.*;

public class connection {
    public static void main(String[] args) throws UnknownHostException, IOException {
        try (Socket socket = new Socket("10.207.106.1", 5000)) {
            PrintWriter pr = new PrintWriter(socket.getOutputStream());
            pr.println("sent");
            pr.flush();

            InputStreamReader inpu = new InputStreamReader(socket.getInputStream());
            BufferedReader input = new BufferedReader(inpu);
            System.out.println("Server: " + input.readLine());
        }

    }
}
