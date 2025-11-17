import java.time.LocalTime;
import java.time.format.DateTimeFormatter;
import java.util.Scanner;

public class Alarm {
    public static void main(String[] args) {
        Scanner scanner = new Scanner(System.in);
        LocalTime alarmTime;
        while (true) {
            clearScreen();
            try {
                DateTimeFormatter formatter = DateTimeFormatter.ofPattern("HH:mm:ss");
                System.out.print("\nEnter an Alarm Time (HH:MM:SS): ");
                alarmTime = LocalTime.parse(scanner.next(), formatter);

                System.out.println("Alarm set for " + alarmTime);
                break;
            } catch (Exception e) {
                System.out.println("Please Enter new Alarm Time\nPress Enter to continue...");
                scanner.nextLine();
                scanner.nextLine();
            }
        }
        Thread alarmThread = new Thread(new Clock(alarmTime, scanner));
        alarmThread.start();
    }

    static void clearScreen() {
        String os = System.getProperty("os.name").toLowerCase();
        try {
            if (os.contains("win")) {
                new ProcessBuilder("cmd", "/c", "cls").inheritIO().start().waitFor();
            } else {
                new ProcessBuilder("clear").inheritIO().start().waitFor();
            }
        } catch (Exception e) {
            e.printStackTrace();
        }
    }
}