public class Main {
    public static void main(String[] args) { //java -cp java Main
        final String student_name_ru = "Панаитов Павел Ильич";
        final String student_name_en = "Pavel";
        final int student_number = 19;
        final String group_name = "М3О-104БВ-26";
        final String language_name = "Java";

        final String student_id = String.format("%s/%02d", group_name, student_number); // javap -c
        final int control_value = 304 * student_number;
        System.out.printf("Hello to 304 from %s, number %d, group %s!%n",
                student_name_en, student_number, group_name);
        System.out.printf("Привет, 304! Это %s, номер %d, группа %s!%n",
                student_name_ru, student_number, group_name);
        System.out.printf("Student ID: %s | Language: %s | Control: %d%n", //-classpath java Main
                student_id, language_name, control_value);
    }
}
