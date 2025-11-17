
import java.io.File;
import java.util.ArrayList;
import java.util.Random;
import java.util.Scanner;

public class Hangman {

    public static void main(String[] args) {
        String path = "hangman_words.txt";

        ArrayList<String> words = new ArrayList<>();
        try {
            File file = new File(path);
            Scanner sc = new Scanner(file);
            while (sc.hasNext()) {
                words.add(sc.next());
            }
            sc.close();

        } catch (Exception e) {
            System.out.println("Error occured ");
            return;
        }

        if (words.isEmpty()) {
            System.out.println("No words found in the file.");
            return;
        }
        Random random = new Random();
        Scanner scanner = new Scanner(System.in);
        String word = words.get(random.nextInt(0, words.size()));

        word = word.toLowerCase();
        ArrayList<Character> arr = new ArrayList<>();
        ArrayList<Character> dict = new ArrayList<>();
        for (int i = 0; i < word.length(); i++) {
            arr.add('_');
            dict.add(word.charAt(i));
        }
        int mistakes = 0;
        int score = 0;
        int n = word.length();
        Boolean end = false;
        while (end == false) {
            clearScreen();
            System.out.println("Score : " + score);
            System.out.println(hang(mistakes));
            System.out.println("Guess the word");
            for (Character character : arr) {
                System.out.print(character + " ");
            }
            System.out.println();
            System.out.println();

            char guess = scanner.next().toLowerCase().charAt(0);
            int index = dict.indexOf(guess);
            if (index >= 0) {
                System.out.println("Correct guess");
                System.out.println("You gain 10 points");
                arr.set(index, guess);
                dict.set(index, '_');
                score += 10;
                n--;
                mistakes--;
            } else {
                System.out.println("Incorrect guess\nYou lose 5 points");
                mistakes++;
                score -= 5;
            }

            if (n == 0) {
                score *= word.length();
                System.out.println("Congratulations you saved him");
                System.out.println("Your final score is " + score);
                System.out.println("The word was " + word);
                end = true;
            } else if (mistakes == 7) {
                System.out.println("Sorry you failed to save him!");
                System.out.println("The word was " + word);
                System.out.println("Your final score is " + score);
                end = true;
            }
            System.out.print("Press enter to continue...");
            scanner.nextLine();
            scanner.nextLine();

        }

        scanner.close();

    }

    static String hang(int incorrectGuesses) {

        return switch (incorrectGuesses) {
            case 1 -> """
                      +---+
                      |   |
                      O   |
                          |
                          |
                          |
                    =========
                    """; // Head
            case 2 -> """
                      +---+
                      |   |
                      O   |
                      |   |
                          |
                          |
                    =========
                    """; // Body
            case 3 -> """
                      +---+
                      |   |
                      O   |
                     /|   |
                          |
                          |
                    =========
                    """; // One arm
            case 4 -> """
                      +---+
                      |   |
                      O   |
                     /|\\  |
                          |
                          |
                    =========
                    """; // Both arms
            case 5 -> """
                      +---+
                      |   |
                      O   |
                     /|\\  |
                     /    |
                          |
                    =========
                    """; // One leg
            case 6 -> """
                      +---+
                      |   |
                      O   |
                     /|\\  |
                     / \\  |
                          |
                    =========
                    """; // Both legs - Game Over
            case 7 -> """
                      +---+
                      |   |
                      X   |
                     /|\\  |
                     / \\  |
                          |
                    =========
                    RIP.....
                    """; // Both legs - Game Over
            default -> """
                      +---+
                      |   |
                          |
                          |
                          |
                          |
                    =========
                    """;

        };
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