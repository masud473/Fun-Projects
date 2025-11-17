import java.io.File;
import java.io.IOException;
import java.util.Scanner;

import javax.sound.sampled.AudioInputStream;
import javax.sound.sampled.AudioSystem;
import javax.sound.sampled.Clip;
import javax.sound.sampled.LineUnavailableException;
import javax.sound.sampled.UnsupportedAudioFileException;

public class Audio {
    public static void main(String[] args) {
        String path = "C:/Users/mdfar/Downloads/Music/night_dancer.wav";
        File file = new File(path);
        String menu = """
                P = Play
                S = Stop
                R = Reset
                Q = Quit

                Enter your choice:  
                """;
        try(Scanner scanner = new Scanner(System.in)) {            
            AudioInputStream ais = AudioSystem.getAudioInputStream(file);
            Clip clip = AudioSystem.getClip();
            clip.open(ais);
            clip.start();
            String response = "";
            while (response.equals("Q")==false) {
                System.out.print(menu);
                response=scanner.next().toUpperCase();
                switch (response) {
                    case "P"->clip.start();
                    case "S"->clip.stop();
                    case "R"->clip.setMicrosecondPosition(0);
                    case "Q"-> clip.close();
                    default ->System.out.println("Invalid Choice");
                }
            }
        } catch (IOException e) {
            System.out.println("Something went wrong");
        } catch (UnsupportedAudioFileException e) {
            System.out.println("Audio File Unsupported");
        } catch (LineUnavailableException e) {
            System.out.println("Error");
        }
        System.out.println("Bye!");
    }

}
