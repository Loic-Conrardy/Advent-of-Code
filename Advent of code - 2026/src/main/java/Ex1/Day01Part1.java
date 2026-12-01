package Ex1;

import java.io.File;
import java.io.FileNotFoundException;
import java.util.*;

public class Day01Part1 {
    public static void main(String[] args) {
        Map<Integer, Integer> IDs = new HashMap<>();
        int result = 1;

        try {
            Scanner reader = new Scanner(new File("./data/Day01.txt"));
            while (reader.hasNext()) {
                int tmp = Integer.parseInt(reader.nextLine());
                IDs.merge(tmp, 1, (existing, newValue) -> existing + 1);
            }
            reader.close();

            List<Map.Entry<Integer, Integer>> mostCommonsIDs = IDs.entrySet().stream()
                    .sorted(Map.Entry.comparingByValue(Comparator.reverseOrder()))
                    .limit(3)
                    .toList();

            for (Map.Entry<Integer, Integer> value : mostCommonsIDs) {
                result *= value.getKey();
            }

            System.out.println("result = " + result);

        } catch (FileNotFoundException e) {
            System.out.println("File not found: " + e);
        }
    }
}
