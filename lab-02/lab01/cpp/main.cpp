#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

int main()
{
    string student_name_ru = "Панаитов Павел Ильич";
    string student_name_en = "Pavel";
    int student_number = 19;
    string group_name = "М3О-104БВ-26";
    string language_name = "C++";
    ostringstream id;
    id << group_name << '/' << setfill('0') << setw(2) << student_number;
    string student_id = id.str();
    int control_value = 304 * student_number;

    cout << "Hello to 304 from " << student_name_en << ", number "
              << student_number << ", group " << group_name << "!\n";
    cout << "Привет, 304! Это " << student_name_ru << ", номер "
              << student_number << ", группа " << group_name << "!\n";
    cout << "Student ID: " << student_id << " | Language: " << language_name
              << " | Control: " << control_value << '\n';
}
