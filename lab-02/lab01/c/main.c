#include <stdio.h>


int main(void) //gcc c/main.c
{
       const char *student_name_ru = "Панаитов Павел Ильич";
       const char *student_name_en = "Pavel";
       const int student_number = 19;
       const char *group_name = "М3О-104БВ-26";
       const char *language_name = "C";
       char student_id[256];
       const int control_value = 304 * student_number; // -o c/main

       snprintf(student_id, sizeof student_id, "%s/%02d", group_name, student_number);
       printf("Hello to 304 from %s, number %d, group %s!\n",
              student_name_en, student_number, group_name);
       printf("Привет, 304! Это %s, номер %d, группа %s!\n",
              student_name_ru, student_number, group_name);
       printf("Student ID: %s | Language: %s | Control: %d\n",
              student_id, language_name, control_value); // ./c/main
       return 0;
}
